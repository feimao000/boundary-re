# pyremote.py -- client for UE4.27 PythonScriptPlugin remote execution (multicast 239.0.0.1:6766).
# Protocol (reverse-engineered from PythonScriptRemoteExecution.cpp, 4.27):
#   UDP JSON: {version:1, magic:"ue_py", type, source, dest?, data?}
#   ping -> pong (data: user/machine/engine_version/project_root...)
#   open_connection (data: command_ip/command_port) -> editor dials our TCP server
#   TCP: {"type":"command","data":{command, unattended, exec_mode}} -> {"type":"command_result",...}
# Usage as CLI:
#   python pyremote.py discover [--timeout 5]
#   python pyremote.py exec --pyfile script.py [--timeout 120]   (auto-discovers one editor)
# Library use: import pyremote; ep = pyremote.EditorConnection(); ep.wait_alive(); print(ep.execute(code))
import json
import socket
import struct
import time
import uuid

MCAST_GRP = "239.0.0.1"
MCAST_PORT = 6766
MAGIC = "ue_py"
PROTOCOL_VERSION = 1


def _msg(type_, source, dest=None, data=None):
    m = {"version": PROTOCOL_VERSION, "magic": MAGIC, "type": type_, "source": source}
    if dest:
        m["dest"] = dest
    if data is not None:
        m["data"] = data
    return json.dumps(m)


class EditorConnection:
    def __init__(self, node_id=None, command_ip="127.0.0.1", tcp_port=0, log=print):
        self.source = str(uuid.uuid4())
        self.node_id = node_id
        self.command_ip = command_ip
        self.log = log
        self.node_info = None
        self.sock_tcp = None  # server socket awaiting editor
        self.conn = None      # established editor connection
        self.conn_addr = None

    # ---- discovery ----
    def ping_once(self, timeout=1.0):
        """Send one ping, return editor node_id + info if a pong addressed to us arrives."""
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.settimeout(timeout)
        try:
            # join group so we also receive the editor's pong broadcast (loopback, TTL=0)
            mreq = struct.pack("4sL", socket.inet_aton(MCAST_GRP), socket.INADDR_ANY)
            s.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
            s.bind(("", MCAST_PORT))
            s.sendto(_msg("ping", self.source).encode("utf-8"), (MCAST_GRP, MCAST_PORT))
            end = time.time() + timeout
            while time.time() < end:
                try:
                    data, addr = s.recvfrom(65536)
                except socket.timeout:
                    break
                try:
                    m = json.loads(data.decode("utf-8", "replace"))
                except ValueError:
                    continue
                if m.get("magic") != MAGIC or m.get("type") != "pong":
                    continue
                if m.get("dest") not in (None, self.source):
                    continue
                info = m.get("data") or {}
                return m.get("source"), info
        finally:
            s.close()
        return None, None

    def wait_alive(self, total=300.0, interval=5.0, progress=None):
        end = time.time() + total
        while time.time() < end:
            nid, info = self.ping_once(timeout=min(interval, 2.0))
            if nid:
                if self.node_id and nid != self.node_id:
                    continue
                self.node_id = nid
                self.node_info = info
                self.log("editor alive: %s" % json.dumps(info, ensure_ascii=False))
                return True
            if progress:
                progress()
            time.sleep(max(0.0, interval - 2.0))
        return False

    # ---- TCP command channel (we are the server; editor dials us) ----
    def _ensure_connection(self, timeout=15.0):
        if self.conn is not None:
            return True
        srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        srv.bind((self.command_ip, 0))
        srv.listen(2)
        port = srv.getsockname()[1]
        srv.settimeout(timeout)
        # ask editor to dial us (broadcast so dest filter matches node id)
        u = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        u.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            mreq = struct.pack("4sL", socket.inet_aton(MCAST_GRP), socket.INADDR_ANY)
            u.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP, mreq)
            u.bind(("", MCAST_PORT))
            u.settimeout(2.0)
            data = {"command_ip": self.command_ip, "command_port": port}
            u.sendto(_msg("open_connection", self.source, self.node_id, data).encode("utf-8"),
                     (MCAST_GRP, MCAST_PORT))
        finally:
            u.close()
        try:
            self.conn, self.conn_addr = srv.accept()
            self.log("editor connected from %s:%s" % self.conn_addr)
            return True
        except socket.timeout:
            srv.close()
            return False
        finally:
            if self.conn is None:
                srv.close()
            else:
                self.sock_tcp = srv  # keep server socket alive while conn used

    def _recv_json(self, timeout=120.0):
        if self.conn is None:
            raise RuntimeError("no editor connection")
        self.conn.settimeout(timeout)
        buf = b""
        end = time.time() + timeout
        while time.time() < end:
            try:
                chunk = self.conn.recv(65536)
            except socket.timeout:
                break
            if not chunk:
                break
            buf += chunk
            # one message per send() on editor side; try incremental JSON parse
            for cut in range(len(buf), 0, -1):
                try:
                    return json.loads(buf[:cut].decode("utf-8")), buf[cut:]
                except ValueError:
                    continue
        raise TimeoutError("no command_result within %ss" % timeout)

    def execute(self, command, exec_mode="ExecuteFile", unattended=True, timeout=180.0):
        if not self._ensure_connection():
            raise RuntimeError("editor did not dial the TCP command server")
        payload = {"command": command, "unattended": unattended, "exec_mode": exec_mode}
        msg = _msg("command", self.source, self.node_id, payload)
        self.conn.sendall(msg.encode("utf-8"))
        result, _rest = self._recv_json(timeout)
        if result.get("type") != "command_result":
            return result
        d = result.get("data") or {}
        return {"success": d.get("success"), "result": d.get("result"), "output": d.get("output")}

    def execute_file(self, path, **kw):
        with open(path, "r", encoding="utf-8") as f:
            return self.execute(f.read(), **kw)

    def close(self):
        try:
            if self.conn is not None:
                self.conn.close()
        except OSError:
            pass


def _main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["discover", "exec"])
    ap.add_argument("--pyfile")
    ap.add_argument("--timeout", type=float, default=120.0)
    ap.add_argument("--exec-mode", default="ExecuteFile")
    ap.add_argument("--wait", type=float, default=300.0, help="wait_alive seconds")
    args = ap.parse_args()
    ep = EditorConnection(log=print)
    if args.mode == "discover":
        nid, info = ep.ping_once(timeout=3.0)
        print(json.dumps({"node": nid, "info": info}, ensure_ascii=False, indent=2))
        return
    if not ep.wait_alive(total=args.wait):
        raise SystemExit("no editor python found within %ss" % args.wait)
    with open(args.pyfile, "r", encoding="utf-8") as f:
        code = f.read()
    res = ep.execute(code, exec_mode=args.exec_mode, timeout=args.timeout)
    print(json.dumps(res, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    _main()
