from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from audit_branches import api


class AuditEncodingTests(unittest.TestCase):
    def test_github_json_uses_utf8_on_windows(self):
        response = '{"title":"quoted \u201d text"}'.encode("utf-8")

        def decode_response(command, **kwargs):
            return response.decode(kwargs.get("encoding", "cp1252"))

        with patch("audit_branches.subprocess.check_output", side_effect=decode_response):
            self.assertEqual(api("pulls"), {"title": "quoted \u201d text"})


if __name__ == "__main__":
    unittest.main()
