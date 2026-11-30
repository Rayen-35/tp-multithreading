import unittest

import numpy as np

from task import Task


class TestTask(unittest.TestCase):
    # TP1: Test the resolution of Ax = B
    def test_work(self):
        task = Task(identifier=1, size=300)

        task.work()

        np.testing.assert_allclose(
            task.a @ task.x,
            task.b,
            rtol=1e-5,
            atol=1e-8,
        )

    # TP3: Test serialization and deserialization
    def test_serialization(self):
        a = Task()

        txt = a.to_json()

        b = Task.from_json(txt)

        self.assertEqual(a, b)


if __name__ == "__main__":
    unittest.main()
