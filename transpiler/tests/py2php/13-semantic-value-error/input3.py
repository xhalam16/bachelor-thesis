
class A:
    def __init__(self: "A"):
        pass
    
    def foo(self: "A") -> int:
        return 2
    
    
    
a = A()

# Error: left side is not assignable
a.foo() = 3
