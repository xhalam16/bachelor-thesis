# this test correctly detects if function does not return value in all code paths


def test() -> int:
    try:
        return 2
    except Exception:
        pass # missing return
