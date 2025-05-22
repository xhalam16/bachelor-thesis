# This test correctly checks the transpilation of complex conditions
x = 1

y = 2

if ((x == 1) and (y == 2)) or ((x == 3) and (((y := y + 1)) == 4)):
    pass
elif (z := x + y):
    print("z = " + str(z))

elif (x != y or type(x) != type(y)):
    pass
elif (x == y and type(x) == type(y)):
    pass
elif x <= y:
    pass
elif x >= y:
    pass
elif x < y:
    pass
elif x > y:
    pass
elif x != y:
    pass
elif (x := x + 1):
    pass
elif x & 10:
    pass
elif y | 10:
    pass
elif x | y:
    pass
elif x & y:
    pass
