#!/usr/bin/env python3
import argparse, csv, hashlib, json, subprocess, threading
from pathlib import Path
import frida
ROOT=Path(__file__).resolve().parents[1]
DEFAULT_VECTORS=ROOT/"tests"/"vectors"/"packed_map_region_event.tsv"
NATIVE_SOURCE=ROOT/"tools"/"packed_map_region_event_native.js"
REFERENCE=ROOT/"reference"/"manifests"/"reference-modules.json"
def load_vectors(path):
    with Path(path).open(newline="",encoding="utf-8") as s: rows=list(csv.DictReader(s,delimiter="\t"))
    return [{"name":r["name"],"values":[int(r[k],16) for k in ("first","second","third","fourth","force")],"configuration":int(r["configuration"],16)} for r in rows]
def digest():
    for m in json.loads(REFERENCE.read_text(encoding="utf-8"))["modules"]:
        if m["file"]=="Ekd5.exe": return m["sha256"]
    raise RuntimeError("missing reference digest")
def run_native(vectors,exe,cwd):
    done=threading.Event(); payloads=[]; errors=[]
    def message(m,_):
        if m.get("type")=="error": errors.append(m.get("stack") or m.get("description")); done.set(); return
        if m.get("type")!="send": return
        p=m.get("payload",{})
        if "error" in p: errors.append(p["error"]); done.set()
        elif p.get("done"): payloads.append(p); done.set()
    source=NATIVE_SOURCE.read_text(encoding="utf-8").replace("__VECTORS__",json.dumps(vectors,separators=(",",":")))
    device=frida.get_local_device(); pid=device.spawn([str(exe)],cwd=str(cwd),stdio="pipe"); session=None
    try:
        session=device.attach(pid); script=session.create_script(source); script.on("message",message); script.load(); device.resume(pid)
        if not done.wait(60): raise TimeoutError("native worker did not finish")
        if errors: raise RuntimeError(errors[0])
        return payloads[0]["rows"]
    finally:
        if session is not None: session.detach()
        try: device.kill(pid)
        except frida.ProcessNotFoundError: pass
def main():
    p=argparse.ArgumentParser(); p.add_argument("--exe",type=Path,required=True); p.add_argument("--working-directory",type=Path); p.add_argument("--cxx-probe",type=Path,required=True); p.add_argument("--vectors",type=Path,default=DEFAULT_VECTORS); p.add_argument("--output",type=Path); a=p.parse_args()
    exe=a.exe.resolve(); vectors=a.vectors.resolve(); probe=a.cxx_probe.resolve(); rows=load_vectors(vectors)
    image_digest=hashlib.sha256(exe.read_bytes()).hexdigest()
    if image_digest!=digest(): raise ValueError("Ekd5.exe digest does not match")
    native=run_native(rows,exe,(a.working_directory or exe.parent).resolve())
    cxx=subprocess.run([str(probe),str(vectors)],check=True,capture_output=True,text=True,encoding="utf-8").stdout.splitlines()
    if cxx!=native:
        for r,x,y in zip(rows,cxx,native):
            if x!=y: print("FAIL:",r["name"]); print("C++:   ",x); print("native:",y); break
        return 1
    output_digest=hashlib.sha256(("\n".join(cxx)+"\n").encode()).hexdigest()
    if a.output:
        a.output.parent.mkdir(parents=True,exist_ok=True)
        a.output.write_text(json.dumps({"schemaVersion":1,"suite":"packed-map-region-event","nativeImage":"Ekd5.exe","nativeImageSha256":image_digest,"cxxProbeSha256":hashlib.sha256(probe.read_bytes()).hexdigest(),"vectorCount":len(rows),"snapshotCount":len(cxx),"outputSha256":output_digest,"functions":["0x00416cbb"]},indent=2)+"\n",encoding="utf-8")
    print(f"PASS: {len(cxx)} packed map-region event snapshots match"); print("output sha256:",output_digest); return 0
if __name__=="__main__": raise SystemExit(main())
