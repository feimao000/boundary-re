# k2cpp.py -- draft translator: k2mem statements (text) -> C++-ish code lines
import os
_REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_RE = os.environ.get("RE_ROOT") or _REPO
_GAME = os.environ.get("BOUNDARY_GAME_DIR") or os.path.normpath(os.path.join(_REPO, "..", "boundary-game"))
_UE = os.path.join(_REPO, "ue")
_UE427 = os.environ.get("UE427_ROOT") or os.path.join(os.environ.get("ProgramFiles", r"C:\Program Files"), "Epic Games", "UE_4.27")
_BRT = os.environ.get("BRT_DIR") or os.path.join(_RE, "BRT")
import re, sys
sys.path.insert(0, os.path.join(_RE, "out"))

def clean(s):
    s=re.sub(r'\s*\[owner=[^\]]*\]','',s)
    s=re.sub(r'\s*/\*EX_[A-Za-z_]+\*/','',s)
    s=s.replace("<nopath owner=null>","<nopath>")
    return ' '.join(s.split())


def split_top(s):
    out=[]; dep=0; cur=''
    for ch in s:
        if ch=='(' or ch=='<' or ch=='[': dep+=1
        elif ch==')' or ch=='>' or ch==']': dep-=1
        if ch==',' and dep==0: out.append(cur); cur=''
        else: cur+=ch
    out.append(cur)
    return [x.strip() for x in out]

def lhs_name(l):
    l=l.strip()
    l=re.sub(r'<nopath>','',l).strip()
    toks=l.split()
    return toks[-1] if toks else l

def conv_expr(e):
    e=e.strip()
    if e.startswith('final '): e=e[6:].strip()
    e=re.sub(r'\bstr \"', '\"', e)
    # math F(...) -> F(...)
    if e.startswith('math '): e=e[5:].strip()
    e=e.replace('noobject','nullptr')
    e=e.replace('self','this')
    # obj(Class) -> Class
    e=re.sub(r'\bobj\(([A-Za-z0-9_]+)\)', r'\1', e)
    # name(X) -> FName("X")
    e=re.sub(r'\bname\(([A-Za-z0-9_]+)\)', r'FName("\1")', e)
    # primitive literals suffix
    def _fl(m):
        v=m.group(1)
        return (v if '.' in v else v+'.0')+'f'
    e=re.sub(r'\bfloat ([0-9.]+)', _fl, e)
    e=re.sub(r'\bint (-?\d+)', r'\1', e)
    return e


def conv_byte(e):
    return re.sub(r'\bbyte (\d+)', r'\1', e)


def _split_top_arrows(s):
    """split on top-level -> / unicode arrow, honoring parens"""
    segs=[]; last=0; dep=0; i=0; n=len(s)
    while i<n:
        ch=s[i]
        if ch=='(': dep+=1
        elif ch==')': dep-=1
        elif dep==0 and (s.startswith('->',i) or s.startswith('\u2192',i)):
            ln=2 if s.startswith('->',i) else 1
            segs.append(s[last:i]); i+=ln; last=i; continue
        i+=1
    segs.append(s[last:])
    return [x.strip() for x in segs]

def _boundary_end(s):
    """length of the leading expression in s: stops at ';' or depth-0 ')'"""
    dep=0
    for q,ch in enumerate(s):
        if ch=='(': dep+=1
        elif ch==')':
            if dep==0: return q
            dep-=1
        elif ch==';' and dep==0: return q
    return len(s)

def _match_paren(s, j):
    """s[j:] starts with 'context(' -> return index of its matching close paren, or -1"""
    dep = 0; k = j + len('context(') - 1; n = len(s)
    while k < n:
        if s[k] == '(': dep += 1
        elif s[k] == ')':
            dep -= 1
            if dep == 0: return k
        k += 1
    return -1

def flatten_nested_ctx(s):
    """resolve nested context(...) innermost-first (right-to-left).
    context(A,+N,M) -> segs...  ==>  A->M->call (last arrow seg containing '(' is the call; others are annotations)"""
    guard = 0
    while 'context(' in s and guard < 30:
        guard += 1
        pos = [m.start() for m in re.finditer(re.escape('context('), s)]
        done = False
        for j in reversed(pos):
            k = _match_paren(s, j)
            if k < 0: continue
            inner = s[j + len('context('):k]
            if 'context(' in inner: continue
            parts = split_top(inner)
            if len(parts) != 3 and len(parts) != 1: continue
            marr = re.match(r'\s*(?:\u2192|->)', s[k+1:])
            if not marr: continue
            alen = marr.end()
            tail_raw = s[k+1+alen:]
            bend = _boundary_end(tail_raw)
            hsegs = [x.strip() for x in _split_top_arrows(tail_raw[:bend])]
            a = conv_byte(conv_expr(parts[0])).strip()
            if len(parts) == 1:
                mem = None
            else:
                mem = parts[2].strip()
            if hsegs and '(' in hsegs[-1]:
                call = hsegs[-1]
                if call.startswith('final '): call = call[6:].strip()
                rep = ('%s->%s' % (a, call)) if mem is None else ('%s->%s->%s' % (a, mem, call))
            else:
                if mem is None: continue
                rep = '%s->%s' % (a, mem)
                # non-call tail: only the leading member token belongs to the
                # context; keep any trailing operators (e.g. `+= RHS`, `== X`)
                m2 = re.match(r'\s*[A-Za-z_][A-Za-z0-9_]*', tail_raw)
                if m2 and m2.end() < bend:
                    bend = m2.end()
                    rep = '%s->%s' % (a, m2.group(0).strip())
            endidx = k + 1 + alen + bend
            s = s[:j] + rep + s[endidx:]
            done = True
            break
        if not done: break
    return s

def rewrite_ctx_embedded(s):
    """replace FIRST context(...) → tail occurrence with obj->tail; repeat until none."""
    out=[]; i=0; n=len(s)
    while i < n:
        j=s.find('context(', i)
        if j<0: out.append(s[i:]); break
        # find matching paren
        dep=0; k=j+len('context(')-1
        while k<n:
            if s[k]=='(': dep+=1
            elif s[k]==')':
                dep-=1
                if dep==0: break
            k+=1
        if k>=n: out.append(s[i:]); break
        inner=s[j+len('context('):k]
        rest=s[k+1:].lstrip()
        arrow = rest.startswith('→') or rest.startswith('->')
        if not arrow: out.append(s[i:k+1]); i=k+1; continue
        rest=rest.lstrip('→').lstrip('->').lstrip() if rest.startswith('→') else rest[2:].lstrip()
        # tail ends at ; or , or )... here take up to next ; or end for whole-expression
        tailend=len(rest)
        dep2=0
        for q,ch in enumerate(rest):
            if ch=='(': dep2+=1
            elif ch==')': dep2-=1
            elif ch==';' and dep2==0: tailend=q; break
        tail=rest[:tailend].strip()
        if tail.startswith('final '): tail=tail[6:]
        parts=split_top(inner)
        if len(parts)==3:
            a,off,mem=parts
            a=conv_byte(conv_expr(a)).strip()
            mem=mem.strip()
            rep='%s->%s' % (a,tail)
            out.append(s[i:j]); out.append(rep)
            i=k+1+len(s[k+1:])-len(rest)+tailend
            # keep the part after tail (e.g. ';') -> continue from there
            i=len(s)-(len(rest)-tailend) if False else (k+1+ (len(s[k+1:])-len(rest)) + tailend)
        else:
            out.append(s[i:k+1]); i=k+1
    return ''.join(out)

def _conv_stmt_inner(c):
    pass

def rewrite_ctx_embedded_ph(s):
    s=rewrite_ctx_embedded(s)
    return conv_byte(s)

def conv_stmt(t):
    """return C++ line(s)"""
    return rewrite_ctx_embedded_ph(conv_stmt_core(flatten_nested_ctx(t)))

def conv_stmt_core(t):
    c=clean(t)
    if c.startswith('jump -> '): return 'goto L_%s;' % c.split()[-1]
    m=re.match(r'^ifnot \((.*)\) goto (\d+)$', c)
    if m: return 'if (!(%s)) goto L_%s;' % (conv_expr(m.group(1)), m.group(2))
    m=re.match(r'^push$', c)
    if c.startswith('pushexec '): return 'PushExecutionFlow(%s);' % c.split()[1]
    if c.startswith('popexecifnot '): return 'if (!(%s)) PopExecutionFlow();' % conv_expr(c[len('popexecifnot '):])
    if c == 'popexec': return 'PopExecutionFlow();'
    if c.startswith('computedjump '): return 'ComputedJump(%s);' % conv_expr(c[len('computedjump '):])
    if c.startswith('let ') or c.startswith('letbool ') or c.startswith('letobj '):
        w,rest=c.split(' ',1); left,rhs=rest.split(' := ',1)
        return '%s = %s;' % (lhs_name(left), conv_expr(rhs))
    if c.startswith('binddelegate '):
        m=re.match(r'binddelegate (.*) to (.*) on (.*)$', c)
        return '%s.BindUFunction(%s, "%s");' % (m.group(2).split()[-1], conv_expr(m.group(3)), m.group(1).strip())
    if c.startswith('addmulticast '):
        a,b=c[len('addmulticast '):].split(' += ',1); return '%s.Add(%s);' % (a,b)
    if c.startswith('removemulticast '):
        a,b=c[len('removemulticast '):].split(' -= ',1); return '%s.Remove(%s);' % (a,b)
    if c.startswith('clearmulticast '): return '%s.Clear();' % c[len('clearmulticast '):]
    if c.startswith('callmulticast '):
        m=re.match(r'callmulticast (.*)\((.*)\)$', c); return '%s.Broadcast(%s);' % (m.group(1), m.group(2)) if m else c+';'
    if c.startswith('math '): return conv_expr(c[5:]) + ';'
    if c.startswith('setarray '):
        a=c[len('setarray '):].split(' = ',1)[0].strip(); return a+'.Reset();'
    if c.startswith('final '): return conv_expr(c[6:]) + ';'
    if c.startswith('local final '): return conv_expr(c[12:]) + ';'
    if c.startswith('letpersistent '):
        left,rhs=c[len('letpersistent '):].split(' := ',1); return '%s = %s;' % (left.strip(), conv_expr(rhs))
    if c == 'return': return 'return;'
    if c == 'nothing': return '; // nothing'
    if c == 'ENDOFSCRIPT': return '/* ENDOFSCRIPT */'
    # top-level context(...) → Call(...)
    if c.startswith('context(') and ('→' in c or '->' in c):
        parts=re.split(r'\s*(?:→|->)\s*', c, 1)
        inner=parts[0][len('context('):-1]
        ps=split_top(inner)
        if len(ps)!=3: return '/*context*/ '+c+';'
        a,b,d=ps
        mem=d.strip()
        tail=conv_expr(parts[1]).strip()
        if tail.startswith('final '): tail=tail[6:].strip()
        return '%s->%s;' % (conv_expr(a), tail)
    # generic call on self: Name(args)
    m=re.match(r'^([^()]+)\((.*)\)$', c)
    if m: return '%s(%s);' % (m.group(1).strip().replace(' ', '_'), conv_expr(m.group(2)))
    if c.startswith('context'): return '/*context*/ '+c+';'
    return '/*TODO*/ '+c+';'

if __name__=="__main__":
    import k2disasm as K, k2mem, k2struct
    uexp=open(K.UEXP,"rb").read(); d=uexp[13482-K.BASE:13482-K.BASE+4634]; sc=d[1511:1511+3111]
    ms,tomem,tot=k2mem.analyze(sc)
    lines=[]; labels=set()
    for o,s in ms:
        for k,t in k2struct.targets_of(s): labels.add(t)
    for o,s in ms:
        if o in labels: lines.append("L_%d:" % o)
        lines.append("    " + conv_stmt(s) + "  // [%04d] %s" % (o, clean(s)[:120]))
    out="\n".join(lines)
    print(out[:3000])
    print("...")
    print("lines",len(lines))
