import os
import sys

CHUNK_SIZE = 100 * 1024 * 1024

def split_file(src_path: str, out_dir: str) -> None:
    os.makedirs(out_dir, exist_ok=True)
    base = os.path.basename(src_path)
    idx = 0
    with open(src_path, "rb") as f:
        while True:
            data = f.read(CHUNK_SIZE)
            if not data:
                break
            part_path = os.path.join(out_dir, f"{base}.part{idx:03d}")
            with open(part_path, "wb") as out:
                out.write(data)
            idx += 1
    print(f"Split {base} into {idx} chunks in {out_dir}")

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python split_chunks_100mb.py <input_file> <out_dir>")
        sys.exit(1)
    split_file(sys.argv[1], sys.argv[2])
