# This test checks if semantic can correctly detect returns

def test() -> int:
    if 1 == 1:
        return 1
    
    return 2


def test2() -> int:
    if 1 == 1:
        return 1
    else:
        return 2

def test3() -> int:
    try:
        pass
    finally:
        return 2

def test4() -> int:
    try:
        return 2
    except Exception:
        return 1


def test5() -> int:
    try:
        pass
    except Exception as E:
        return 1
    
    return 2


def test6() -> int:
    try:
        pass
    except Exception as E:
        return 1
    except Exception as e2:
        return 3
    
    return 32


def test7() -> int:
    try:
        while True:
            return 1
        
        return 9
    except Exception as e:
        return 2
    except Exception as e2:
        return 3
    


def test8() -> int:
    if 1 == 1:
        while 2 == 2:
            return 1
        
        return 0
    else:
        return 9
    

