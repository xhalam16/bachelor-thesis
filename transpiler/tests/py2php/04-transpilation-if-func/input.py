# This file contains some general Python code that will be transpiled to PHP.
x = 5

y = 10

global_var1 = 20

global_var2 = 30

def add(a: int, b: int) -> int:
    global global_var1, global_var2
    global_var1 = 50
    print(("global var2 is: " + str(global_var2)) + "\n")

    return a + b


r = add(x, y)

if r > 10:
    print("The result is greater than 10.")
else:
    print("The result is 10 or less.")


# This is a comment
# This is a multi-line comment
# End of generated code

