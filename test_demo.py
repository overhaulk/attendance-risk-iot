import json
from pathlib import Path
import unittest


class DemoTests(unittest.TestCase):
    def test_courses_have_consistent_synthetic_records(self):
        for course in ("IOT", "Java"):
            table = json.loads(Path(course + ".json").read_text())
            self.assertEqual(len(table["data"]), 12)
            for i, row in enumerate(table["data"], start=1):
                self.assertEqual(row[:2], [f"Demo Student {i:02d}", 1000+i])
                self.assertEqual(len(row), len(table["headers"]))
                self.assertTrue(set(row[2:-4]) <= {"P","A"})

    def test_dashboard_reads_local_courses(self):
        script = Path("script.js").read_text(encoding="utf8")
        self.assertNotIn("script.google.com", script)
        for filename in ("IOT.json", "Java.json"):
            self.assertIn(filename, script)
            self.assertTrue(Path(filename).is_file())
