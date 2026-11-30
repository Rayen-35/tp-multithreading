from multiprocessing.managers import BaseManager
from queue import Queue

task_queue = Queue()
result_queue = Queue()


class QueueManager(BaseManager):
    pass


class QueueClient:
    def __init__(self, host="127.0.0.1", port=50000):
        self.manager = QueueManager(
            address=(host, port),
            authkey=b"tp-multithreading",
        )

        self.manager.connect()

        self.task_queue = self.manager.get_task_queue()
        self.result_queue = self.manager.get_result_queue()


def get_task_queue():
    return task_queue


def get_result_queue():
    return result_queue


if __name__ == "__main__":
    QueueManager.register("get_task_queue", callable=get_task_queue)

    QueueManager.register("get_result_queue", callable=get_result_queue)

    manager = QueueManager(
        address=("127.0.0.1", 50000),
        authkey=b"tp-multithreading",
    )

    print("QueueManager started...")

    server = manager.get_server()
    server.serve_forever()

else:
    QueueManager.register("get_task_queue")
    QueueManager.register("get_result_queue")
