import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from audio_evidence import summarize


def bridge(n, seconds, underruns=0, drops=0):
    return (f"[gba-audio-probe] pushes={n} audio={seconds}s bridge_underrun={underruns}(0.00/s) "
            f"stretch=0ms(ev=0) overflow_drops={drops} fill_ms=60.0 corr=+0.000% "
            "trim_events=0 trimmed_frames=0 gt_compile=0.0ms(+0.0ms)")


def direct(n, seconds, underruns=0):
    return (f"[gba-audio-probe] direct pushes={n} audio={seconds}s "
            f"queue=60.0ms min=50.0ms max=70.0ms underrun={underruns} "
            "block_nonzero=6/8 rms=10.0 peak=25")


class AudioTests(unittest.TestCase):
    def test_bridge(self):
        x = summarize(["unrelated", bridge(120, 2.0, 1), bridge(240, 4.0, 2, 3)])
        self.assertEqual(x["transport"], "bridge")
        self.assertEqual(x["post_first_window_underruns"], 1)
        self.assertEqual(x["post_first_window_overflow_drops"], 3)
        self.assertEqual(x["post_first_window_seconds"], 2)

    def test_direct(self):
        x = summarize([direct(120, 2), direct(240, 4)])
        self.assertEqual(x["nonzero_fraction"], 0.75)
        self.assertEqual(x["peak_s16"], 25)
        self.assertNotIn("overflow_drops", x)

    def test_reject_missing_mixed_and_nonmonotonic(self):
        for lines in ([], [bridge(120, 2)], [bridge(120, 2), direct(240, 4)],
                      [bridge(240, 4), bridge(120, 2)],
                      [bridge(120, 2, 2), bridge(240, 4, 1)],
                      [bridge(120, 2, drops=5), bridge(240, 4, drops=2)],
                      [bridge(120, 2), "[gba-audio-probe] broken"]):
            with self.assertRaises(ValueError):
                summarize(lines)


if __name__ == "__main__":
    unittest.main()
