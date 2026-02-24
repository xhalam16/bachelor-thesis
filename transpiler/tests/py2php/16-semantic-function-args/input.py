
def test(a: int, b: int, c: int) -> int:
    return a + b + c

def test2(a: int, b: int, c: int) -> int:
    return a + b + c


# this is ok
test(1, 2, 3)

# this is error - invalid number of arguments
test(1, 2)
