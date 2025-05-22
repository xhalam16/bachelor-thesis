class Base:
    def __init__(self: "Base"):
        pass
    
class Derived(Base):
    pass


# this is fine
x = Base()

# missing ctor
d = Derived()
