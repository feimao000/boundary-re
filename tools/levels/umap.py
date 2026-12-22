# -*- coding: utf-8 -*-
"""umap_probe.py -- scratch UE4.27 cooked map parser (will be promoted to tools/levels)."""
import struct, os, sys
from collections import defaultdict

MAGIC = 0x9E2A83C1

class Reader:
    __slots__=("d","p")
    def __init__(self, d, p=0): self.d=d; self.p=p
    def u8(self): v=self.d[self.p]; self.p+=1; return v
    def u32(self): v=struct.unpack_from("<I",self.d,self.p)[0]; self.p+=4; return v
    def i32(self): v=struct.unpack_from("<i",self.d,self.p)[0]; self.p+=4; return v
    def i64(self): v=struct.unpack_from("<q",self.d,self.p)[0]; self.p+=8; return v
    def f32(self): v=struct.unpack_from("<f",self.d,self.p)[0]; self.p+=4; return v
    def f64(self): v=struct.unpack_from("<d",self.d,self.p)[0]; self.p+=8; return v
    def guid(self): g=self.d[self.p:self.p+16]; self.p+=16; return g
    def fstr(self):
        n=self.i32()
        if n==0: return ""
        if n>0:
            s=self.d[self.p:self.p+n-1].decode("utf-8","replace"); self.p+=n; return s
        n=-n; s=self.d[self.p:self.p+2*n-2].decode("utf-16le","replace"); self.p+=2*n; return s

def parse_summary(d):
    r=Reader(d); o={}
    o["tag"]=r.u32()
    if o["tag"]!=MAGIC: raise ValueError("bad magic %08X" % o["tag"])
    o["legacy"]=r.i32(); o["legacy_ue3"]=r.i32(); o["ue4"]=r.i32(); o["licensee"]=r.i32()
    cc=r.i32(); o["customs"]=[]
    for _ in range(cc):
        g=r.guid().hex(); v=r.i32(); o["customs"].append((g,v))
    o["total_header"]=r.i32(); o["folder"]=r.fstr(); o["flags"]=r.u32()
    o["name_count"]=r.i32(); o["name_offset"]=r.i32()
    if not (o["flags"] & 0x80000000): o["localization_id"]=r.fstr()
    o["gath_count"]=r.i32(); o["gath_offset"]=r.i32()
    o["exp_count"]=r.i32(); o["exp_offset"]=r.i32()
    o["imp_count"]=r.i32(); o["imp_offset"]=r.i32()
    o["dep_offset"]=r.i32()
    o["soft_count"]=r.i32(); o["soft_offset"]=r.i32()
    o["search_offset"]=r.i32(); o["thumb_offset"]=r.i32()
    o["guid"]=r.guid().hex()
    o["summary_end"]=r.p
    return o

class Package:
    def __init__(self, path):
        self.path=path
        ismap=path.lower().endswith(".umap")
        if path.lower().endswith(".uasset"): ismap=False
        if not (path.lower().endswith(".umap") or path.lower().endswith(".uasset")):
            ismap=os.path.exists(path+".umap")
        base=(path[:-5] if ismap else path[:-7]) if (path.lower().endswith(".umap") or path.lower().endswith(".uasset")) else path
        self.uexp_path=base+".uexp"
        self.map_path=base+(".umap" if ismap else ".uasset")
        self.A=open(self.map_path,"rb").read()
        self.U=open(self.uexp_path,"rb").read() if os.path.exists(self.uexp_path) else b""
        self.o=parse_summary(self.A); o=self.o
        # names
        r=Reader(self.A,o["name_offset"]); self.names=[]
        for _ in range(o["name_count"]):
            self.names.append(r.fstr()); r.u32()
        # imports: cooked packages (PKG_FilterEditorOnly, 0x80000000) use 28-byte FObjectImport;
        # editor-saved packages append an FName PackageName -> 36 bytes (see ObjectResource.cpp).
        self.cooked = bool(o["flags"] & 0x80000000)
        imp_stride = 28 if self.cooked else 36
        self.imports=[]
        for i in range(o["imp_count"]):
            p=o["imp_offset"]+i*imp_stride
            cpi,cpn,cni,cnn,outer,oni,onn=struct.unpack_from("<iiiiiii",self.A,p)
            self.imports.append(dict(idx=i,cpi=cpi,cpn=cpn,cni=cni,cnn=cnn,outer=outer,oni=oni,onn=onn))
        # exports
        self.exports=[]
        for i in range(o["exp_count"]):
            p=o["exp_offset"]+i*104
            cls,sup,tpl,outr,nidx,nnum=struct.unpack_from("<6i",self.A,p)
            flags=struct.unpack_from("<I",self.A,p+24)[0]
            size,off=struct.unpack_from("<qq",self.A,p+28)
            self.exports.append(dict(idx=i,cls=cls,sup=sup,tpl=tpl,outr=outr,nidx=nidx,nnum=nnum,name=self.fname(nidx,nnum),flags=flags,size=size,off=off))
        self._ipath={}; self._epath={}

    def fname(self, idx, num=0):
        if idx==0 and num==0: return "None"
        if idx<0 or idx>=len(self.names): return "?%d"%idx + ("_%d"%num if num else "")
        return self.names[idx] + ("_%d"%num if num>0 else "")

    def import_path(self, i, depth=0):
        if i in self._ipath: return self._ipath[i]
        it=self.imports[i]; nm=self.fname(it["oni"],it["onn"])
        if it["outer"]<0:
            outer=self.import_path(-it["outer"]-1, depth+1)
            path=(outer+"."+nm) if outer else nm
        elif it["outer"]>0:
            path=self.export_path(it["outer"]-1, depth+1)+"."+nm
        else:
            path=nm
        self._ipath[i]=path
        return path

    def export_path(self, i, depth=0):
        if i in self._epath: return self._epath[i]
        e=self.exports[i]; nm=self.fname(e["nidx"],e["nnum"])
        if e["outr"]<0:
            p=self.import_path(-e["outr"]-1, depth+1)+"."+nm
        elif e["outr"]>0:
            p=self.export_path(e["outr"]-1, depth+1)+"."+nm
        else:
            p=nm
        self._epath[i]=p
        return p

    def class_of(self, e):
        c=e["cls"]
        if c<0:
            it=self.imports[-c-1]
            return self.fname(it["oni"], it["onn"])
        if c>0:
            return "EXP:"+self.fname(self.exports[c-1]["nidx"],self.exports[c-1]["nnum"])
        return "Class"

    def resolve_obj(self, idx):
        """FPackageIndex -> (kind, path). kind 'import'/'export'/'none' plus path."""
        if idx==0: return ("none","None")
        if idx<0:
            return ("import", self.import_path(-idx-1))
        if idx>0:
            return ("export", self.export_path(idx-1))
        return ("none","?")

    def data(self, e):
        """bytes of export (split .uexp for cooked maps; absolute offset inside a standalone editor-saved .umap)"""
        if not self.U:
            return self.A[e["off"]:e["off"]+e["size"]]
        rel=e["off"]-len(self.A)
        if rel<0: raise ValueError("export %d offset before header end (%d < %d)" % (e["idx"],e["off"],len(self.A)))
        return self.U[rel:rel+e["size"]]

    def class_name(self, e):
        c=e["cls"]
        if c<0:
            it=self.imports[-c-1]
            return self.fname(it["oni"], it["onn"])
        if c>0:
            return self.fname(self.exports[c-1]["nidx"],self.exports[c-1]["nnum"])
        return "Class"

    def export_by_class(self, name):
        return [e for e in self.exports if self.class_name(e)==name]

    def level_export(self):
        for e in self.exports:
            if self.class_name(e)=="Level": return e
        return None

# ---------------- low-level tag parsing helpers ----------------

def _read_fname(buf, p):
    idx,num=struct.unpack_from("<ii",buf,p)
    return idx,num,p+8

# known native struct sizes (cooked serialization = raw native layout unless tagged)
STRUCT_FIXED = {
    "Vector": 12, "Rotator": 12, "Vector2D": 8, "Vector4": 16, "LinearColor": 16,
    "Color": 4, "Guid": 16, "Box": 25, "BoxSphereBounds": 28, "Quat": 16,
    "IntPoint": 8, "IntVector": 12, "Matrix": 64, "Transform": 40,
    "TwoVectors": 24, "Plane": 16, "Sphere": 16, "Box2D": 20,
}

def decode_struct(name, val):
    """decode a raw struct value to a python-ish dict; returns raw-truncated if unknown"""
    n=len(val)
    try:
        if name=="Vector" and n>=12:
            return [round(x,4) for x in struct.unpack_from("<3f",val,0)]
        if name=="Rotator" and n>=12:
            return [round(x,4) for x in struct.unpack_from("<3f",val,0)]
        if name=="Vector2D" and n>=8:
            return [round(x,4) for x in struct.unpack_from("<2f",val,0)]
        if name=="Vector4" and n>=16:
            return [round(x,4) for x in struct.unpack_from("<4f",val,0)]
        if name=="LinearColor" and n>=16:
            return [round(x,5) for x in struct.unpack_from("<4f",val,0)]
        if name=="Color" and n>=4:
            # FColor is stored B,G,R,A in memory on little-endian (see Color.h); return R,G,B,A
            return [val[2], val[1], val[0], val[3]]
        if name=="Guid" and n>=16:
            return val[:16].hex()
        if name=="Quat" and n>=16:
            return [round(x,5) for x in struct.unpack_from("<4f",val,0)]
        if name=="Box" and n>=25:
            a=struct.unpack_from("<3f",val,0); b=struct.unpack_from("<3f",val,12)
            return {"min":[round(x,3) for x in a],"max":[round(x,3) for x in b],"valid":val[24]}
        if name=="BoxSphereBounds" and n>=28:
            o=struct.unpack_from("<3f",val,0); e=struct.unpack_from("<3f",val,12); r=struct.unpack_from("<f",val,24)[0]
            return {"origin":[round(x,3) for x in o],"extent":[round(x,3) for x in e],"radius":round(r,3)}
    except Exception:
        pass
    return {"_raw": val[:64].hex(), "_size": n}

def split_tag(buf, p):
    """parse one FPropertyTag header; returns (info, value_start)"""
    nidx,nnum,p=_read_fname(buf,p)
    if nidx==0 and nnum==0:
        return {"name":"None","end":True}, p
    tidx,tnum,p=_read_fname(buf,p)
    size,aidx=struct.unpack_from("<ii",buf,p); p+=8
    # type is a name; only index 0..N with number 0 normally
    tn=(tidx,tnum)
    tag={"nidx":nidx,"nnum":nnum,"tidx":tidx,"tnum":tnum,"size":size,"array_index":aidx}
    return tag, p

def parse_tag_header(buf, p, nm):
    nidx,nnum=struct.unpack_from("<ii",buf,p); p+=8
    if (nidx==0 and nnum==0) or nm(nidx,nnum)=="None":
        return None, p
    tag={"name":nm(nidx,nnum),"nidx":nidx,"nnum":nnum}
    tidx,tnum=struct.unpack_from("<ii",buf,p); p+=8
    typ=nm(tidx,tnum); tag["type"]=typ
    size,aidx=struct.unpack_from("<ii",buf,p); p+=8
    tag["size"]=size; tag["array_index"]=aidx
    if typ=="StructProperty":
        sidx,snum=struct.unpack_from("<ii",buf,p); p+=8
        tag["struct"]=nm(sidx,snum); p+=16  # guid
    elif typ=="BoolProperty":
        tag["bool"]=buf[p]; p+=1
    elif typ=="ByteProperty":
        eidx,enum=struct.unpack_from("<ii",buf,p); p+=8; tag["enum"]=nm(eidx,enum)
    elif typ=="EnumProperty":
        eidx,enum=struct.unpack_from("<ii",buf,p); p+=8; tag["enum"]=nm(eidx,enum)
    elif typ=="ArrayProperty":
        iidx,inm=struct.unpack_from("<ii",buf,p); p+=8; tag["inner"]=nm(iidx,inm)
    elif typ=="SetProperty":
        iidx,inm=struct.unpack_from("<ii",buf,p); p+=8; tag["inner"]=nm(iidx,inm)
    elif typ=="MapProperty":
        iidx,inm=struct.unpack_from("<ii",buf,p); p+=8; tag["inner"]=nm(iidx,inm)
        vidx,vnm=struct.unpack_from("<ii",buf,p); p+=8; tag["value"]=nm(vidx,vnm)
    elif typ=="StructProperty" : pass
    hg=buf[p]; p+=1
    if hg: p+=16
    tag["value_start"]=p
    return tag, p

def decode_value(pkg, tag, val):
    """decode a property value (bytes). Returns python friendly object."""
    typ=tag["type"]; n=len(val)
    if typ=="BoolProperty": return bool(tag.get("bool"))
    if typ=="FloatProperty": return round(struct.unpack_from("<f",val,0)[0],5) if n>=4 else None
    if typ=="DoubleProperty": return struct.unpack_from("<d",val,0)[0] if n>=8 else None
    if typ=="IntProperty": return struct.unpack_from("<i",val,0)[0] if n>=4 else None
    if typ=="Int64Property": return struct.unpack_from("<q",val,0)[0] if n>=8 else None
    if typ=="UInt32Property": return struct.unpack_from("<I",val,0)[0] if n>=4 else None
    if typ=="UInt16Property": return struct.unpack_from("<H",val,0)[0] if n>=2 else None
    if typ=="Int16Property": return struct.unpack_from("<h",val,0)[0] if n>=2 else None
    if typ=="UInt64Property": return struct.unpack_from("<Q",val,0)[0] if n>=8 else None
    if typ in ("ByteProperty","EnumProperty"):
        # UE4.27 cooked: enum-typed byte/enum properties are serialized as an FName
        # (e.g. "EComponentMobility::Static"); plain bytes are 1 byte.
        if n>=8:
            i,num=struct.unpack_from("<ii",val,0); return pkg.fname(i,num)
        if n==1: return val[0]
        if n==4: return struct.unpack_from("<i",val,0)[0]
        return None
    if typ=="NameProperty":
        i,num=struct.unpack_from("<ii",val,0) if n>=8 else (0,0)
        return pkg.fname(i,num)
    if typ=="StrProperty":
        try: return val[4:].split(b"\0")[0].decode("utf-8","replace")
        except Exception: return val[:64].hex()
    if typ=="ObjectProperty":
        idx=struct.unpack_from("<i",val,0)[0] if n>=4 else 0
        return pkg.resolve_obj(idx)[1]
    if typ=="ClassProperty":
        idx=struct.unpack_from("<i",val,0)[0] if n>=4 else 0
        return pkg.resolve_obj(idx)[1]
    if typ=="SoftObjectProperty":
        # FSoftObjectPath: FName asset path name + FString subpath (UE4.27)
        try:
            i,num=struct.unpack_from("<ii",val,0); s=pkg.fname(i,num)
            return {"soft":s}
        except Exception: return {"_raw":val[:48].hex()}
    if typ=="StructProperty":
        return decode_struct(tag.get("struct","?"), val)
    if typ=="ArrayProperty":
        return decode_array(pkg, tag, val)
    return {"_type":typ,"_raw":val[:64].hex(),"_size":n}

def decode_array(pkg, tag, val):
    inner=tag.get("inner")
    if len(val)<4: return []
    n=struct.unpack_from("<i",val,0)[0]
    p=4
    if n<0 or n>200000: return {"_raw":val[:64].hex(),"_size":len(val)}
    out=[]
    try:
        if inner=="ObjectProperty" or inner=="ClassProperty" or inner=="InterfaceProperty":
            for i in range(n):
                idx=struct.unpack_from("<i",val,p)[0]; p+=4
                out.append(pkg.resolve_obj(idx)[1])
            return out
        if inner=="FloatProperty":
            return [round(x,4) for x in struct.unpack_from("<%df"%n,val,p)]
        if inner=="IntProperty":
            return list(struct.unpack_from("<%di"%n,val,p))
        if inner=="ByteProperty":
            return list(val[p:p+n])
        if inner=="NameProperty":
            for i in range(n):
                a,b=struct.unpack_from("<ii",val,p); p+=8; out.append(pkg.fname(a,b))
            return out
        if inner=="StructProperty":
            # inner tag precedes the data
            dummy=[0]
            itag,p2=parse_tag_header(val,p,lambda i,num=0: pkg.fname(i,num))
            if itag is None: return {"_raw":val[:64].hex(),"_size":len(val)}
            sname=itag.get("struct","?")
            p3=p2
            fixed=STRUCT_FIXED.get(sname)
            if fixed is not None:
                for i in range(n):
                    out.append(decode_struct(sname, val[p3:p3+fixed])); p3+=fixed
                return {"struct":sname,"items":out}
            return {"struct":sname,"count":n,"inner_size":itag.get("size"),"_raw":val[p:p+64].hex(),"_size":len(val),"_datastart":p3}
        if inner=="StrProperty":
            for i in range(n):
                ln=struct.unpack_from("<i",val,p)[0]; p+=4
                if ln>0: out.append(val[p:p+ln-1].decode("utf-8","replace")); p+=ln
                elif ln<0: out.append(val[p:p-2*ln-2].decode("utf-16le","replace")); p+=-2*ln
                else: out.append("")
            return out
    except Exception as ex:
        return {"_err":str(ex),"_raw":val[:64].hex(),"_size":len(val)}
    return {"struct":inner,"count":n,"_raw":val[:64].hex(),"_size":len(val)}

def parse_props(pkg, buf, start=0, end=None, limit=4000):
    """parse tagged property list. Returns (props dict name->decoded, props list, bytes consumed end pos)"""
    if end is None: end=len(buf)
    p=start; props=[]; d={}
    nm=pkg.fname
    for _ in range(limit):
        if p+8>end: break
        tag,p2=parse_tag_header(buf,p,nm)
        if tag is None:
            p=p2; break
        vs=p2; ve=vs+tag["size"]
        if ve>end:
            props.append({**tag,"_truncated":True}); p=end; break
        val=buf[vs:ve]
        dec=decode_value(pkg,tag,val)
        rec={"name":tag["name"],"type":tag["type"],"size":tag["size"],"ai":tag.get("array_index",0),"val":dec}
        if tag.get("struct"): rec["struct"]=tag["struct"]
        if tag.get("inner"): rec["inner"]=tag["inner"]
        props.append(rec)
        if rec["ai"]==0 or tag["name"] not in d: d[tag["name"]]=dec
        p=ve
    return d, props, p


# ============================================================
# Matrix / transform helpers (UE FMatrix row-vector convention)
# ============================================================
import math

def _deg(x): return x * 180.0 / math.pi
def _rad(x): return x * math.pi / 180.0

def fmat_identity():
    return [1.0,0,0,0, 0,1.0,0,0, 0,0,1.0,0, 0,0,0,1.0]

def fmat_from_trs(loc=(0,0,0), rot=(0,0,0), scale=(1,1,1)):
    """loc/rot(degrees pitch,yaw,roll)/scale -> FMatrix-like 16 floats (rows = X/Y/Z axes, row3 = translation)."""
    p, y, r = [_rad(v) for v in rot]
    cp, sp = math.cos(p), math.sin(p); cy, sy = math.cos(y), math.sin(y); cr, sr = math.cos(r), math.sin(r)
    sx, sy_, sz = scale
    x = (cp*cy*sx, cp*sy*sx, sp*sx)
    yy = ((sr*sp*cy - cr*sy)*sy_, (sr*sp*sy + cr*cy)*sy_, (-sr*cp)*sy_)
    z = ((-(cr*sp*cy + sr*sy))*sz, (cy*sr - cr*sp*sy)*sz, (cr*cp)*sz)
    return [x[0],x[1],x[2],0.0, yy[0],yy[1],yy[2],0.0, z[0],z[1],z[2],0.0, loc[0],loc[1],loc[2],1.0]

def fmat_mul(a, b):
    """row-vector convention: v' = v * a * b"""
    out = [0.0]*16
    for i in range(4):
        a0,a1,a2,a3 = a[i*4:i*4+4]
        for j in range(4):
            out[i*4+j] = a0*b[j] + a1*b[4+j] + a2*b[8+j] + a3*b[12+j]
    return out

def fmat_to_trs(m):
    rows = [m[0:3], m[4:7], m[8:11]]
    sx = math.sqrt(sum(v*v for v in rows[0])); sy = math.sqrt(sum(v*v for v in rows[1])); sz = math.sqrt(sum(v*v for v in rows[2]))
    tr = [round(m[12],4), round(m[13],4), round(m[14],4)]
    if sx < 1e-9 or sy < 1e-9 or sz < 1e-9:
        return {"loc": tr, "rot":[0.0,0.0,0.0], "scale":[round(sx,5),round(sy,5),round(sz,5)]}
    x = [v/sx for v in rows[0]]; y = [v/sy for v in rows[1]]; z = [v/sz for v in rows[2]]
    det = x[0]*(y[1]*z[2]-y[2]*z[1]) - x[1]*(y[0]*z[2]-y[2]*z[0]) + x[2]*(y[0]*z[1]-y[1]*z[0])
    if det < 0:
        sx = -sx; x = [-v for v in x]
    pitch = _deg(math.atan2(x[2], math.sqrt(x[0]*x[0]+x[1]*x[1])))
    yaw = _deg(math.atan2(x[1], x[0]))
    roll = _deg(math.atan2(-y[2], z[2]))
    return {"loc": tr, "rot":[round(pitch,4),round(yaw,4),round(roll,4)], "scale":[round(sx,5),round(sy,5),round(sz,5)]}

def parse_component_tail(rest):
    """Trailing UObject block after tagged properties: int32 0, int32 N, N * (01 01 + Guid16)."""
    if len(rest) < 8: return None
    z, n = struct.unpack_from("<ii", rest, 0)
    if z != 0 or n < 0 or n > 64: return None
    p = 8 + 18*n
    if p > len(rest): return None
    return p

def parse_ism_tail(rest):
    """UInstancedStaticMeshComponent::Serialize tail (after UObject guid block):
       bool bCooked(4), BulkSerialize PerInstanceSMData [elemSize=64,count,FMatrix*count],
       BulkSerialize PerInstanceSMCustomData [4,count,float*count], uint64 renderDataSize + data."""
    p = parse_component_tail(rest)
    if p is None: return None
    if p + 12 > len(rest): return None
    bc = struct.unpack_from("<i", rest, p)[0]; p += 4
    esz, cnt = struct.unpack_from("<ii", rest, p); p += 8
    if bc not in (0, 1) or esz != 64 or cnt < 0 or cnt > 40000: return None
    mats = []
    for i in range(cnt):
        mats.append(struct.unpack_from("<16f", rest, p)); p += 64
    if p + 8 > len(rest): return None
    cesz, ccnt = struct.unpack_from("<ii", rest, p); p += 8
    if cesz != 4 or ccnt < 0 or ccnt > 200000: return None
    custom = list(struct.unpack_from("<%df" % ccnt, rest, p)) if ccnt else []
    p += ccnt*4
    rds = 0
    if bc == 1:  # cooked ISM: trailing render data blob; editor-saved ISM has bCooked=0 and none
        if p + 8 > len(rest): return None
        rds = struct.unpack_from("<Q", rest, p)[0]; p += 8
    return {"instances":[fmat_to_trs(m) for m in mats], "custom": custom,
            "render_data_size": rds, "left": len(rest)-p, "matrices": mats, "cooked": bc}


# ============================================================
# Level extraction
# ============================================================

LIGHT_CLASSES = {"PointLight", "SpotLight", "RectLight", "DirectionalLight", "SkyLight", "AtmosphericFog", "ExponentialHeightFog"}
VOLUME_CLASSES = {"BlockingVolume", "NavMeshBoundsVolume", "LightmassImportanceVolume", "PostProcessVolume",
                  "PrecomputedVisibilityVolume", "TriggerVolume", "PhysicsVolume", "KillZVolume", "PainCausingVolume",
                  "AudioVolume", "PostProcessVolume", "ReverbVolume", "CullDistanceVolume", "LightmassCharacterIndirectDetailVolume",
                  "NavMeshBoundsVolume"}

def _norm_mobility(v):
    if isinstance(v, str):
        s = v.split("::")[-1]
        return {"Static":0, "Stationary":1, "Movable":2}.get(s, 0)
    if isinstance(v, int): return v
    return 0

def _norm_mesh_ref(m):
    """Normalise object references that cooked maps store relative to the 'None' package
    (e.g. 'None.Cube' -> engine BasicShapes Cube)."""
    if not isinstance(m, str):
        return None
    if m.startswith("None.") and len(m) > 5:
        nm = m[5:].split(".")[0]
        return "/Engine/BasicShapes/%s.%s" % (nm, nm)
    return m

def extract_level(pkg):
    """Extract actors/components/lights/instances from a cooked UE4.27 map package."""
    exps = pkg.exports
    level = None
    for e in exps:
        if pkg.class_name(e) == "Level":
            level = e; break
    if level is None:
        raise ValueError("no Level export")
    level_idx = level["idx"]
    children = {}
    for e in exps:
        if e["outr"] > 0:
            children.setdefault(e["outr"]-1, []).append(e["idx"])
    path2idx = {}
    for e in exps:
        try: path2idx[pkg.export_path(e["idx"])] = e["idx"]
        except Exception: pass

    props_cache = {}
    def get_props(idx):
        if idx not in props_cache:
            e = exps[idx]; b = pkg.data(e)
            d, props, end = parse_props(pkg, b)
            props_cache[idx] = (d, props, end, len(b))
        return props_cache[idx]

    def subtree(idx):
        out = [idx]; stack = [idx]
        while stack:
            cur = stack.pop()
            for c in children.get(cur, []):
                out.append(c); stack.append(c)
        return out

    def comp_world(comp_idx, memo, depth=0):
        if comp_idx in memo: return memo[comp_idx]
        d, props, end, size = get_props(comp_idx)
        loc = d.get("RelativeLocation") or [0.0,0.0,0.0]
        rot = d.get("RelativeRotation") or [0.0,0.0,0.0]
        scl = d.get("RelativeScale3D") or [1.0,1.0,1.0]
        if not (isinstance(loc,list) and isinstance(rot,list) and isinstance(scl,list)):
            loc, rot, scl = [0.0,0.0,0.0], [0.0,0.0,0.0], [1.0,1.0,1.0]
        local = fmat_from_trs(loc, rot, scl)
        parent = d.get("AttachParent")
        world = local
        if isinstance(parent, str) and parent in path2idx and depth < 32:
            pidx = path2idx[parent]
            if pidx != comp_idx:
                world = fmat_mul(local, comp_world(pidx, memo, depth+1))
        memo[comp_idx] = world
        return world

    # ---- top-level objects attached to the level ----
    actor_idxs = []
    world_settings = []
    for e in exps:
        if e["outr"] == level_idx + 1:
            cls = pkg.class_name(e)
            if cls in ("WorldSettings",):
                world_settings.append(e["idx"])
            elif cls in ("Model", "NavigationSystemModuleConfig", "MapBuildDataRegistry"):
                continue
            else:
                actor_idxs.append(e["idx"])

    items = []
    bp_actors = []
    seen_comp = set()
    for aidx in actor_idxs:
        a = exps[aidx]; acls = pkg.class_name(a)
        ad, aprops, aend, asize = get_props(aidx)
        sub = subtree(aidx)
        comps = [i for i in sub if i != aidx and "Component" in pkg.class_name(exps[i])]
        memo = {}
        # transforms for all comps in this actor's subtree
        for ci in comps:
            comp_world(ci, memo)
        # root: prefer RootComponent prop, else first comp
        root_path = ad.get("RootComponent")
        root_idx = path2idx.get(root_path) if isinstance(root_path, str) else None
        if root_idx is None and comps: root_idx = comps[0]
        root_trs = fmat_to_trs(memo[root_idx]) if root_idx is not None and root_idx in memo else {"loc":[0.0,0.0,0.0],"rot":[0.0,0.0,0.0],"scale":[1.0,1.0,1.0]}
        tags = ad.get("Tags") if isinstance(ad.get("Tags"), list) else []

        sm_emitted = 0
        for ci in comps:
            c = exps[ci]; ccls = pkg.class_name(c)
            cprops, cplist, cend, csize = get_props(ci)
            trs = fmat_to_trs(memo[ci])
            if ccls == "InstancedStaticMeshComponent":
                rest = pkg.data(c)[cend:]
                tail = parse_ism_tail(rest)
                mesh = _norm_mesh_ref(cprops.get("StaticMesh")); mats = cprops.get("OverrideMaterials") or []
                n_inst = 0
                if tail:
                    insts = tail["instances"]
                    n_inst = len(insts)
                    for k, itrs in enumerate(insts):
                        im = fmat_from_trs(itrs["loc"], itrs["rot"], itrs["scale"])
                        wt = fmat_to_trs(fmat_mul(im, memo[ci]))
                        items.append({"kind":"static_mesh", "name":"%s#%s.%d" % (a["name"], c["name"], k),
                                      "actor": a["name"], "actor_cls": acls, "component": c["name"],
                                      "mesh": mesh if isinstance(mesh,str) else None,
                                      "materials": mats if isinstance(mats,list) else [],
                                      "loc": wt["loc"], "rot": wt["rot"], "scale": wt["scale"],
                                      "mobility": _norm_mobility(cprops.get("Mobility")),
                                      "source": "ism", "ism_count": n_inst})
                        sm_emitted += 1
                else:
                    items.append({"kind":"static_mesh", "name":"%s#%s" % (a["name"], c["name"]),
                                  "actor": a["name"], "actor_cls": acls, "component": c["name"],
                                  "mesh": mesh if isinstance(mesh,str) else None,
                                  "materials": mats if isinstance(mats,list) else [],
                                  "loc": trs["loc"], "rot": trs["rot"], "scale": trs["scale"],
                                  "mobility": _norm_mobility(cprops.get("Mobility")),
                                  "source": "ism", "ism_count": 0, "warning": "ism_tail_parse_failed"})
                    sm_emitted += 1
                continue
            if ccls == "StaticMeshComponent" or ccls == "StaticMeshComponent0":
                mesh = _norm_mesh_ref(cprops.get("StaticMesh")); mats = cprops.get("OverrideMaterials") or []
                items.append({"kind":"static_mesh", "name": a["name"],
                              "actor": a["name"], "actor_cls": acls, "component": c["name"],
                              "mesh": mesh if isinstance(mesh,str) else None,
                              "materials": mats if isinstance(mats,list) else [],
                              "loc": trs["loc"], "rot": trs["rot"], "scale": trs["scale"],
                              "mobility": _norm_mobility(cprops.get("Mobility")),
                              "cast_shadow": bool(cprops.get("CastShadow", True)),
                              "source": "actor"})
                sm_emitted += 1

        if sm_emitted > 0:
            continue

        # no static mesh components -> classify the actor itself
        if acls in LIGHT_CLASSES or acls.endswith("Light"):
            lp = {}
            if root_idx is not None:
                rp, rplist, rend, rsize = get_props(root_idx)
                for k, v in rp.items():
                    if k in ("RelativeLocation","RelativeRotation","RelativeScale3D","AttachParent","AttachChildren","AttachSocketName","BodyInstance","LightGuid","StreamingTextureData","StreamingTextureBuildInfo"): continue
                    lp[k] = v
            items.append({"kind":"light", "name": a["name"], "cls": acls,
                          "loc": root_trs["loc"], "rot": root_trs["rot"], "scale": root_trs["scale"],
                          "props": lp, "root_cls": pkg.class_name(exps[root_idx]) if root_idx is not None else None})
            continue
        if acls in VOLUME_CLASSES or acls.endswith("Volume"):
            vp = {}
            for k, v in ad.items():
                if k in ("RootComponent","Brush","BrushComponent","BrushType","BrushBuilder"): continue
                if isinstance(v, (str,int,float,bool,list,dict)): vp[k] = v
            items.append({"kind":"volume", "name": a["name"], "cls": acls,
                          "loc": root_trs["loc"], "rot": root_trs["rot"], "scale": root_trs["scale"],
                          "props": vp})
            continue
        # generic actor (BP etc.): props + root transform
        op = {}
        for k, v in ad.items():
            if k in ("RootComponent","InstanceComponents","BlueprintCreatedComponents","Brush","BrushComponent","BrushBuilder"): continue
            if isinstance(v, (str,int,float,bool,list,dict)): op[k] = v
        items.append({"kind":"other", "name": a["name"], "cls": acls,
                      "loc": root_trs["loc"], "rot": root_trs["rot"], "scale": root_trs["scale"],
                      "props": op})
        bp_actors.append({"name": a["name"], "cls": acls, "components": [pkg.class_name(exps[i]) for i in comps]})

    # ---- world settings / level info ----
    ws = {}
    for widx in world_settings:
        wd, wprops, wend, wsize = get_props(widx)
        for k, v in wd.items():
            if isinstance(v, (str,int,float,bool,list,dict)): ws[k] = v
    ld, lprops, lend, lsize = get_props(level_idx)
    level_info = {}
    for k in ("MapBuildData", "LevelBuildDataId", "WorldSettings", "Model"):
        if k in ld: level_info[k] = ld[k] if isinstance(ld[k], str) else None

    return {
        "items": items,
        "world_settings": ws,
        "level": level_info,
        "bp_actors": bp_actors,
        "export_count": len(exps),
        "import_count": len(pkg.imports),
        "name_count": len(pkg.names),
    }
