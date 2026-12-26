"""Regression checks for the AI-assisted starter cache."""
import subprocess

def cache(ways, trace):
    data = "".join(f"{address:x}\n" for address in trace)
    return tuple(map(int, subprocess.check_output(
        ["./cache", str(ways)], input=data, text=True
    ).split()))

if __name__ == "__main__":
    assert cache(1, [0,1,63,64]) == (2,2)
    conflict = [0,32768]*500
    assert cache(1, conflict) == (0,1000)
    assert cache(2, conflict) == (998,2)
    assert cache(2, [0,32768,0,65536,32768]) == (1,4)
    assert cache(4, [64*i for i in range(512)]*2) == (512,512)
    print("All five baseline checks passed.")
