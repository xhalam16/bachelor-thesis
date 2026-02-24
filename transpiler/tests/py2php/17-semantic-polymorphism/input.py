class B:
    def __init__(self: "B"):
        print("B.__init__")


class C(B):
    def __init__(self: "C"):
        print("C.__init__")


class MyException(Exception):
    def __init__(self: "MyException"):
        print("MyException.__init__")



b = B()
c = C()

def takeB(b: B):
    print("takeB")

# this is ok
takeB(b)

# this is also ok
takeB(c)

try:
    raise MyException()
except MyException:
    print("MyException")
except Exception as e:
    print("Exception")
finally:
    print("finally")
