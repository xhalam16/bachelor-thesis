# this test correctly detects if function does not return value in all code paths


def test() -> int:
    if True:
        return 1
    elif False:
        return 2
    elif 1 == 1:
        return 3
    elif 1 == 2:
        pass
    else:
        return 4
