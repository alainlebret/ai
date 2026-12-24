import os
from pathlib import Path
import subprocess
import sys
from textwrap import dedent

ROOT = Path(__file__).resolve().parents[1]
ASTAR = ROOT / "exemplier/recherche/astar"
QLEARNING = ROOT / "exemplier/apprentissage/q-learning"


def commands(program, folder, java_class, py_file):
    build = ROOT / "build"
    return {
        "C": [build / "c" / program],
        "C++": [build / "cpp" / program],
        "Rust": [build / "rust" / program],
        "Java": [os.environ.get("JAVA", "java"), "-cp", build / "java", java_class],
        "Python": [sys.executable, folder / "python" / py_file],
    }


def check_cases(programs, cases):
    for language, command in programs.items():
        for label, data, expected in cases:
            result = subprocess.run(
                command,
                input=dedent(data).strip() + "\n",
                text=True,
                capture_output=True,
                timeout=15,
            )
            if expected is None:
                if result.returncode == 0:
                    raise SystemExit(f"{label} ({language}): expected an input error")
                continue
            wanted = dedent(expected).strip() + "\n"
            if result.returncode != 0 or result.stdout != wanted:
                raise SystemExit(
                    f"{label} ({language})\n"
                    f"Expected:\n{wanted}Received:\n{result.stdout}{result.stderr}"
                )
            print(f"OK {label} ({language})")


def main():
    astar_cases = [
        ("A* workshop", (ASTAR / "atelier.txt").read_text(),
         "Expanded: S A C D G\nPath: S A C D G\nCost: 4"),
        ("A* improved route", """
            A D
            4
            A 0
            B 0
            C 0
            D 0
            5
            A B 10
            A C 1
            C B 1
            B D 2
            C D 9
            """, "Expanded: A C B D\nPath: A C B D\nCost: 4"),
        ("A* unreachable", "A C\n3\nA 0\nB 0\nC 0\n1\nA B 1",
         "Expanded: A B\nPath: none\nCost: unreachable"),
        ("A* start is the goal", "A A\n1\nA 0\n0",
         "Expanded: A\nPath: A\nCost: 0"),
        ("A* inconsistent heuristic", "A B\n2\nA 2\nB 0\n1\nA B 1", None),
    ]
    q_cases = [
        ("Q-learning workshop", (QLEARNING / "atelier.txt").read_text(), """
            C D: target=-1.000 q=-0.500
            D G: target=11.000 q=5.500
            C D: target=1.750 q=0.625
            D G: target=11.000 q=8.250
            """),
        ("Q-learning negative best value", """
            1 0.5
            3
            A B
            B C
            B D
            3
            B C -4 C 1
            B D -2 D 1
            A B 1 B 0
            """, """
            B C: target=-4.000 q=-4.000
            B D: target=-2.000 q=-2.000
            A B: target=0.000 q=0.000
            """),
        ("Q-learning terminal step ignores future value", """
            1 1
            2
            A B
            B C
            2
            B C 10 C 1
            A B 1 B 1
            """, """
            B C: target=10.000 q=10.000
            A B: target=1.000 q=1.000
            """),
        ("Q-learning missing next action", "1 1\n1\nA B\n1\nA B 1 B 0", None),
    ]
    check_cases(commands("astar", ASTAR, "AStar", "astar.py"), astar_cases)
    check_cases(commands("q-learning", QLEARNING, "QLearning", "q_learning.py"), q_cases)


if __name__ == "__main__":
    main()
