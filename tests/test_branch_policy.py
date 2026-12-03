import sys
from pathlib import Path
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from branch_policy import validate
from audit_branches import eligible

class PolicyTests(unittest.TestCase):
    def test_development(self):
        for branch in ("feature/menu", "fix/save", "hardening/audio", "dependabot/github_actions/a"):
            validate("development", branch, True, ["src/main.cpp"])
        validate("development", "external-branch", False, ["src/main.cpp"])
        with self.assertRaises(ValueError):
            validate("development", "master", True, ["src/main.cpp"])
    def test_cdos_slice_tracking(self):
        paths = ["src/main.cpp", "ROADMAP.md", "HANDOFF.md", "docs/CDOS_PARITY.md"]
        for branch in ("f1-menu", "sdlgpu", "controls", "mods", "audio", "launcher"):
            validate("development", "feature/cdos-" + branch, True, paths)
        for path in paths[1:]:
            with self.subTest(path=path), self.assertRaisesRegex(ValueError, "tracking files"):
                validate("development", "feature/cdos-f1-menu", True,
                         [changed for changed in paths if changed != path])
        with self.assertRaisesRegex(ValueError, "one CDOS slice"):
            validate("development", "feature/cdos-all", True, paths)

    def test_cleanup(self):
        branch = {"name": "feature/test", "commit": {"sha": "old"}, "protected": False}
        pr = {"state": "closed", "merged_at": "date", "head": {"sha": "old"}, "base": {"ref": "development"}}
        self.assertEqual(eligible(branch, [pr]), "development")
        for permanent in ("development", "master", "main", "release-candidate"):
            self.assertIsNone(eligible({**branch, "name": permanent}, [pr]))
        self.assertIsNone(eligible({**branch, "protected": True}, [pr]))
        self.assertIsNone(eligible({**branch, "commit": {"sha": "new"}}, [pr]))
        self.assertIsNone(eligible(branch, [pr, {"state": "open"}]))
    def test_publication(self):
        validate("master", "docs/public-dashboard", True, ["README.md", "assets/dashboard/a.svg"])
        for head, same, paths in [("feature/game", True, ["README.md"]),
                                  ("docs/public-dashboard", False, ["README.md"]),
                                  ("docs/public-dashboard", True, ["src/main.cpp"]),
                                  ("docs/public-dashboard", True, ["assets/readme/a.exe"]),
                                  ("docs/public-dashboard", True, [])]:
            with self.assertRaises(ValueError):
                validate("master", head, same, paths)
if __name__ == "__main__":
    unittest.main()
