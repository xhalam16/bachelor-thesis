
class Base:
    def __init__(self : "Base"):
        self._protected : int = 1
        self.__private : int = 2
        self.pblic : int = 3

    def get_protected(self: "Base") -> int:
        return self._protected

    def get_private(self: "Base") -> int:
        return self.__private
    
class Derived(Base):
    def __init__(self: "Derived"):
        pass

    def a(self: "Derived") -> int:
        return self._protected

    def b(self: "Derived") -> int:
        # This will not work
        return self.__private
