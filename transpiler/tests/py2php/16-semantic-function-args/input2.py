class Test:
    def __init__(self: "Test"):
        pass
    
    def test(self: "Test", a: int, b: int) -> int:
        return a + b
    
    
    
t = Test()

# this is ok
t.test(1, 2)

# this is error - invalid number of arguments
t.test(1, 2, 3)
