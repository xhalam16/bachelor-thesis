# Thesis example demo
# Classes + Exceptions
class MyE(Exception):
    def __init__(self: "MyE", message: str):
        # No support for parent ctor call
        self._message : str = message


    def customGetMessage(self: "MyE") -> str:
        return self._message


class Person:
    def __init__(self: "Person", name: str):
        self.__name : str = name


    def riskyOperation(self: "Person"):
        raise MyE("Risky")

# infered as Person
p = Person("John")

try:
    p.riskyOperation()
except MyE as e:
    print(e.customGetMessage())
except Exception:
    print("Fallthrough", "Another")
finally:
    print('Finally')
