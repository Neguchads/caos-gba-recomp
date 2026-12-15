"""Unit checks for the read-only portfolio branch governance contract."""
import copy
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from branch_governance import audit, validate
from audit_branches import squash_equivalent


class BranchGovernanceTests(unittest.TestCase):
    def setUp(self):
        self.policy = json.loads((ROOT / ".github/branch-governance.json").read_text(encoding="utf-8"))

    def test_reference_policy(self):
        self.assertEqual(validate(self.policy), [])

    def test_caos_publication_exception(self):
        policy = copy.deepcopy(self.policy)
        policy.update(publication="master", permanent=["master", "development"], allowedPrefixes=["feature/", "docs/"])
        report = audit(policy, ["master", "development", "feature/f1"])
        self.assertFalse(report["missingPermanent"])
        self.assertFalse(report["aboveTarget"])
        self.assertFalse(report["aboveTotalTarget"])
        two = audit(policy, ["master", "development", "feature/f1", "docs/branches"])
        self.assertFalse(two["aboveTarget"])
        self.assertFalse(two["aboveTotalTarget"])
        three = audit(policy, ["master", "development", "feature/f1", "docs/branches", "feature/audio"])
        self.assertTrue(three["aboveTarget"])
        self.assertTrue(three["aboveTotalTarget"])

    def test_state_and_bot_refs(self):
        self.policy["exceptions"] = sorted(set(self.policy["exceptions"]) | {"automation/cdos-state", "release-please--branches--main"})
        result = audit(self.policy, self.policy["permanent"] + ["automation/cdos-state", "release-please--branches--main", "dependabot/pip/x", "archive/recovery", "docs/branches"])
        self.assertEqual(len(result["exempt"]), 4)
        self.assertTrue(result["aboveTotalTarget"])
        self.assertEqual(result["nonExemptTopics"], 1)
        self.assertFalse(result["cleanupAuthorized"])

    def test_budget_and_legacy_are_advisory(self):
        refs = self.policy["permanent"] + ["fix/a", "fix/b", "fix/c", "old-long-name", "docs/x", "docs/y"]
        result = audit(self.policy, refs)
        self.assertTrue(result["aboveTarget"])
        self.assertTrue(result["aboveExceptionalTotal"])
        self.assertEqual(result["legacy"], ["old-long-name"])
        self.assertFalse(result["cleanupAuthorized"])

    def test_missing_permanent(self):
        self.assertEqual(audit(self.policy, [self.policy["publication"]])["missingPermanent"], ["development"])

    def test_invalid_authority_and_schema(self):
        for changes in ({"agentMayDeleteRefs": True}, {"targetActiveTopics": True}, {"targetActiveTopics": 3}, {"targetTotalBranches": 5}, {"targetTotalBranches": True}, {"permanent": ["main", "main"]}, {"publication": []}, {"allowedPrefixes": ["FIX/"]}, {"exceptions": [None]}, {"version": "2"}):
            with self.subTest(changes=changes):
                self.assertTrue(validate({**self.policy, **changes}))
        self.assertTrue(validate([]))

    def test_squash_equivalence(self):
        pr = {"head": {"sha": "h"}, "merged_at": "date", "merge_commit_sha": "m"}
        records = {"git/commits/h": {"tree": {"sha": "tree"}},
                   "git/commits/m": {"tree": {"sha": "tree"}},
                   "compare/m...development": {"behind_by": 0}}
        self.assertTrue(squash_equivalent(pr, "h", "development", records.__getitem__))
        self.assertFalse(squash_equivalent(pr, "different", "development", records.__getitem__))
        records["compare/m...development"]["behind_by"] = 1
        self.assertFalse(squash_equivalent(pr, "h", "development", records.__getitem__))
        records["compare/m...development"]["behind_by"] = 0
        records["git/commits/m"]["tree"]["sha"] = "other"
        self.assertFalse(squash_equivalent(pr, "h", "development", records.__getitem__))

    def test_duplicate_inventory_rejected(self):
        with self.assertRaises(ValueError):
            audit(self.policy, ["main", "main"])


if __name__ == "__main__":
    unittest.main()

