# This file contains ALLOWED type conversions
# in Sub(Python)


b = 3 or 4.0 or None or False

r2 = 3 + 3.0

con = "abc" + "def"

# bitwise operators require leftside numeric and rightside integer
ok = 3 | 3

ok2 = 3.0 & 3

ok3 = 3.0 & 3

# this is also valid as implicitly convertible to bool
i = not 3.0

b = not 3 and not 4.0 and not None and not False

# relational operators compatibility:
# int op int
# int op float
# float op int
# float op float
# string op string

# this is ok
r1 = 3 < 3.0

r11 = 3 > 3.0

r3 = "abcd" <= "abcde"

rr = 3.0 >= 3.0

rr2 = 3.0 <= 3
# this would fail
# r4 = 3 < "abc"

# unary plus minus

integer = 3
double = 3.0

unary_plus_int = +3

unary_plus_int2 = +integer

unary_plus_float = +3.0

unary_plus_float2 = +double

unary_minus_int = -3

unary_minus_int2 = -integer

unary_minus_float = -3.0

unary_minus_float2 = -double

# compount assignment require numeric
integer += 1
integer += 1.0

double += 1
double += 1.0

integer -= 1
integer -= 1.0

double -= 1
double -= 1.0

integer *= 1
integer *= 1.0

double *= 1
double *= 1.0

integer /= 1
integer /= 1.0

double /= 1
double /= 1.0

integer //= 1
integer //= 1.0

double //= 1
double //= 1.0


