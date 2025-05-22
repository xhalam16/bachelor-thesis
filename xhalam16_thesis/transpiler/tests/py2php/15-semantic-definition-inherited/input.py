class Base:
    def __init__(self: "Base"):
        self.x : int = 0
        self._s : str = "Base"
        
class Derived(Base):
    def __init__(self: "Derived"):
        
        self.x = 1
        self._s = "Derived"
        self.h : int = 2
