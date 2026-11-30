import os

# Limiter les bibliothèques numériques à un thread
os.environ["OMP_NUM_THREADS"] = "1"
os.environ["OPENBLAS_NUM_THREADS"] = "1"
os.environ["MKL_NUM_THREADS"] = "1"
os.environ["BLIS_NUM_THREADS"] = "1"

import numpy as np

from task import Task


def benchmark():
    size = 2500
    repetitions = 5

    np.random.seed(42)

    task = Task(identifier=0, size=size)

    # Sauvegarder la tâche pour le benchmark C++
    with open("benchmark_task.json", "w", encoding="utf-8") as file:
        file.write(task.to_json())

    print("===== PYTHON NUMPY BENCHMARK =====")
    print(f"Matrix size: {size}")
    print("Threads requested: 1")
    print(f"Repetitions: {repetitions}")

    # Échauffement
    task.work()

    total_time = 0.0

    for _ in range(repetitions):
        task.work()
        total_time += task.time

    average = total_time / repetitions

    residual = np.linalg.norm(task.a @ task.x - task.b)

    print(f"Average time: {average:.6f} seconds")
    print(f"Residual error: {residual:.6e}")


if __name__ == "__main__":
    benchmark()
