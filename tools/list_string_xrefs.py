exec(open('tools/samp_db.py').read())
import re
# all strings in .rdata -> xrefs -> function
rd = [s for s in P.sections if s.Name.startswith(b'.rdata')][0]
data = img[rd.VirtualAddress:rd.VirtualAddress+rd.Misc_VirtualSize]
out = open('analysis/dumps/string_xrefs.txt','w',encoding='utf-8')
for m in re.finditer(rb'[\x09\x0a\x20-\x7e]{4,}', data):
    rva = rd.VirtualAddress+m.start()
    xs = db['xrefs'].get(rva)
    if xs:
        fs = sorted({func_of(x) for x in xs if func_of(x)})
        out.write("%08x %-60r funcs=%s\n" % (rva+base, m.group().decode()[:60], ",".join("%08x"%(f+base) for f in fs)))
