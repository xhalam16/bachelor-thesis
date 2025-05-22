# Following code demonstrates the use of a class and exception handling
class MyException(Exception):
    
    def __init__(self: "MyException", message: str):
        # Normally, we would call the parent constructor
        # But sub(PHP) does not support it (yet)
        self._message = message


    def customGetMessage(self: "MyException") -> str:
        return self._message


class Person:
    
    def __init__(self: "Person", name: str):
        self.__name: str = name


    def riskyOperation(self: "Person"):
        raise MyException("This is a risky operation")


    def __myPrivateMethod(self: "Person"):
        print("This is a private method")


    def _myProtectedMethod(self: "Person"):
        print("This is a protected method")


    def callBoth(self: "Person"):
        self.__myPrivateMethod()

        self._myProtectedMethod()



# p gets infered as Person
p = Person("John Doe")

try:
    p.riskyOperation()

except MyException as e:
    print(e.customGetMessage())

except Exception:
    print("This is a fallthrough")

finally:
    print("Finally block executed.")

