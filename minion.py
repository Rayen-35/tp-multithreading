from manager import QueueClient


class Minion(QueueClient):
    def __init__(self):
        super().__init__()

    def run(self):
        print("Minion started...")

        while True:
            # Receive a task
            task = self.task_queue.get()

            print(f"Processing task {task.identifier}")

            # Execute the task
            task.work()

            # Send the result
            self.result_queue.put(task)

            print(f"Task {task.identifier} completed in {task.time:.4f} seconds")


if __name__ == "__main__":
    minion = Minion()
    minion.run()
