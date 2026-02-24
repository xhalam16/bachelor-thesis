# this test correctly detects if function does not return value in all code paths


def test() -> int:
    if True:
        return 1
    elif False:
        return 2
    # this code path does not return a value
    # return 3
