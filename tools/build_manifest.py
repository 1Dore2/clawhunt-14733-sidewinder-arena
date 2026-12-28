import io, os, hashlib, subprocess, json, datetime

R = r"I:\codex文件\clawhunt\deliver\14733"

def git(args):
    return subprocess.run(["git", "-C", R] + args, capture_output=True, text=True).stdout

tracked = [p for p in git(["ls-files"]).splitlines() if p and p != "manifest.json"]
files = []
for rel in tracked:
    full = os.path.join(R, rel.replace("/", os.sep))
    data = open(full, "rb").read()
    files.append({"path": rel, "bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()})
files.sort(key=lambda x: x["path"])
head = git(["rev-parse", "--short", "HEAD"]).strip()
now = datetime.datetime.now().astimezone().isoformat(timespec="seconds")
m = {
    "schema": "clawhunt-manifest/1",
    "task_id": 14733,
    "generated_at": now,
    "commit_before_commit": head,
    "file_count": len(files),
    "total_bytes": sum(f["bytes"] for f in files),
    "files": files,
}
io.open(os.path.join(R, "manifest.json"), "w", encoding="utf-8", newline="\n").write(json.dumps(m, ensure_ascii=False, indent=2) + "\n")
print("manifest files=%d bytes=%d commit=%s" % (len(files), m["total_bytes"], head))
