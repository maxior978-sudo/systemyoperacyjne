import csv
import sys
from collections import deque
from dataclasses import dataclass

@dataclass
class Process:
    name: str
    length: int
    start: int

    def __post_init__(self):
        self.time_left = self.length

def run_round_robin(processes, quantum):
    waiting = deque(processes)
    ready = deque()
    time = 0

    while waiting or ready:
        while waiting and waiting[0].start <= time:
            p = waiting.popleft()
            ready.append(p)
            print(f"T={p.start}: New process {p.name} is waiting for execution (length={p.length})")

        if not ready:
            print(f"T={time}: No processes currently available")
            time += 1
            continue

        p = ready.popleft()
        used = min(quantum, p.time_left)
        p.time_left -= used
        print(f"T={time}: {p.name} will be running for {used} time units. Time left: {p.time_left}")
        time += used

        while waiting and waiting[0].start <= time - 1:
            new_p = waiting.popleft()
            ready.append(new_p)
            print(f"T={new_p.start}: New process {new_p.name} is waiting for execution (length={new_p.length})")

        if p.time_left == 0:
            print(f"T={time}: Process {p.name} has been finished")
        else:
            ready.append(p)

    print(f"T={time}: No more processes in queues")

def main():
    filename = sys.argv[1]
    quantum = int(sys.argv[2])

    processes = []
    with open(filename, newline="", encoding="utf-8-sig") as f:
        for name, length, start in csv.reader(f):
            if name:
                processes.append(Process(name, int(length), int(start)))

    run_round_robin(processes, quantum)

if __name__ == "__main__":
    main()