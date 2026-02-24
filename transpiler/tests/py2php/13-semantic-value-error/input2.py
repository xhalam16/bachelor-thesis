

def foo() -> int:
    return 1


# Error: left side is not assignable
foo() = 3
