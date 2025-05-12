def test(x: int , y: float, z: str, a: list|dict, b: None):
    pass

# this is a fail - cannot pass int to None
test(1, 2.0, "3", [1, 2, 3], 3)
