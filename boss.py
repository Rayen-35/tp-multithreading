import time

from manager import QueueClient
from task import Task


class Boss(QueueClient):
    def __init__(self, number_of_tasks=5):
        super().__init__()
        self.number_of_tasks = number_of_tasks

    def run(self):
        start = time.perf_counter()

        # Send tasks as JSON
        for i in range(self.number_of_tasks):
            task = Task(identifier=i)
            self.task_queue.put(task.to_json())
            print(f"Task {task.identifier} sent")

        # Receive and deserialize results
        for _ in range(self.number_of_tasks):
            task = Task.from_json(self.result_queue.get())
            print(f"Task {task.identifier} completed in {task.time:.4f} seconds")

        total_time = time.perf_counter() - start
        print(f"Total time: {total_time:.4f} seconds")


if __name__ == "__main__":
    boss = Boss()
    boss.run()
