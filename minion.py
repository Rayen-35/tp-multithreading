from manager import QueueClient
from task import Task


class Minion(QueueClient):
    def __init__(self):
        super().__init__()

    def run(self):
        print("Minion started...")

        while True:
            # Receive and deserialize a task
            task = Task.from_json(self.task_queue.get())

            print(f"Processing task {task.identifier}")

            # Execute the task
            task.work()

            # Serialize and send the result
            self.result_queue.put(task.to_json())

            print(f"Task {task.identifier} completed in {task.time:.4f} seconds")


if __name__ == "__main__":
    minion = Minion()
    minion.run()
