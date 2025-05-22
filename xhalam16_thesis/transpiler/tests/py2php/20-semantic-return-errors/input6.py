# this test correctly detects if function does not return value in all code paths


def test() -> int:
    try:
        pass
    except Exception:
        return 3
