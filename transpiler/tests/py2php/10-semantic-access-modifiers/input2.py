
class Base:
    def __init__(self : "Base"):
        pass

    def __private_method(self: "Base") -> int:
        return 1
    
class Derived(Base):
    def __init__(self: "Derived"):
        pass

    def b(self: "Derived") -> int:
        # This will not work
        return self.__private_method()
