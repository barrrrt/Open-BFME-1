// cl: /DNDEBUG /MD /EHsc

class Rva006E7B50Body
{
public:
    int body() const;

private:
    char m_padding[0x10];
    int m_value;
};

// ?body@Rva006E7B50Body@@QBEHXZ
int Rva006E7B50Body::body() const
{
    return m_value;
}

class Rva006F4590Body
{
public:
    int body() const;

private:
    char m_padding[0x4C];
    int m_value;
};

// ?body@Rva006F4590Body@@QBEHXZ
int Rva006F4590Body::body() const
{
    return m_value;
}

class Rva006F5FD0Body
{
public:
    int body() const;
};

// ?body@Rva006F5FD0Body@@QBEHXZ
int Rva006F5FD0Body::body() const
{
    return 0;
}

class Rva006F6CA0Body
{
public:
    unsigned char body() const;

private:
    char m_padding[0x7C];
    unsigned char m_value;
};

// ?body@Rva006F6CA0Body@@QBEEXZ
unsigned char Rva006F6CA0Body::body() const
{
    return m_value;
}

class Rva006F6CC0Body
{
public:
    void body();

private:
    char m_padding[0x95];
    unsigned char m_value;
};

// ?body@Rva006F6CC0Body@@QAEXXZ
void Rva006F6CC0Body::body()
{
    m_value = 1;
}

class Rva006F6CD0Body
{
public:
    Rva006F6CD0Body *body();
};

// ?body@Rva006F6CD0Body@@QAEPAV1@XZ
Rva006F6CD0Body *Rva006F6CD0Body::body()
{
    return this;
}

class Rva006F6D00Body
{
public:
    int body() const;

private:
    char m_padding[0x8C];
    int m_value;
};

// ?body@Rva006F6D00Body@@QBEHXZ
int Rva006F6D00Body::body() const
{
    return m_value;
}

class Rva006F7600Body
{
public:
    Rva006F7600Body *body();
};

// ?body@Rva006F7600Body@@QAEPAV1@XZ
Rva006F7600Body *Rva006F7600Body::body()
{
    return this;
}

class Rva006F7620Body
{
public:
    Rva006F7620Body *body();
};

// ?body@Rva006F7620Body@@QAEPAV1@XZ
Rva006F7620Body *Rva006F7620Body::body()
{
    return this;
}

class Rva006F9FC0Body
{
public:
    int body() const;

private:
    char m_padding[0x24];
    int m_value;
};

// ?body@Rva006F9FC0Body@@QBEHXZ
int Rva006F9FC0Body::body() const
{
    return m_value;
}

class Rva006FBDA0Body
{
public:
    int body() const;

private:
    char m_padding[0x38];
    int m_value;
};

// ?body@Rva006FBDA0Body@@QBEHXZ
int Rva006FBDA0Body::body() const
{
    return m_value;
}

class Rva00701E80Body
{
public:
    int body() const;

private:
    char m_padding[0x0C];
    int m_value;
};

// ?body@Rva00701E80Body@@QBEHXZ
int Rva00701E80Body::body() const
{
    return m_value;
}

class Rva00703B90Body
{
public:
    int body() const;

private:
    char m_padding[0x58];
    int m_value;
};

// ?body@Rva00703B90Body@@QBEHXZ
int Rva00703B90Body::body() const
{
    return m_value;
}

class Rva00703BA0Body
{
public:
    int body() const;

private:
    char m_padding[0x60];
    int m_value;
};

// ?body@Rva00703BA0Body@@QBEHXZ
int Rva00703BA0Body::body() const
{
    return m_value;
}

class Rva00703BD0Body
{
public:
    int body() const;

private:
    char m_padding[0x14];
    int m_value;
};

// ?body@Rva00703BD0Body@@QBEHXZ
int Rva00703BD0Body::body() const
{
    return m_value;
}

class Rva00703BE0Body
{
public:
    int body() const;

private:
    char m_padding[4];
    int m_value;
};

// ?body@Rva00703BE0Body@@QBEHXZ
int Rva00703BE0Body::body() const
{
    return m_value;
}

class Rva00703BF0Body
{
public:
    int body() const;

private:
    char m_padding[8];
    int m_value;
};

// ?body@Rva00703BF0Body@@QBEHXZ
int Rva00703BF0Body::body() const
{
    return m_value;
}

class Rva00703C30Body
{
public:
    int body() const;

private:
    char m_padding[0x10];
    int m_value;
};

// ?body@Rva00703C30Body@@QBEHXZ
int Rva00703C30Body::body() const
{
    return m_value;
}

// Retail reaches 0x003D4E20 and 0x007C1100 only through their thunks, and the thunk
// table rules out the SceneClass names they used to carry.
class Rva003D4E20Body
{
public:
    void setFlag(bool value);

private:
    char m_padding[0x1C];
    bool m_flag;
};

// ?setFlag@Rva003D4E20Body@@QAEX_N@Z
void Rva003D4E20Body::setFlag(bool value)
{
    m_flag = value;
}

class Rva007C1100Object
{
public:
    virtual ~Rva007C1100Object();
};

class Rva007C1100Body
{
public:
    void destroy(Rva007C1100Object *object);
};

// ?destroy@Rva007C1100Body@@QAEXPAVRva007C1100Object@@@Z
void Rva007C1100Body::destroy(Rva007C1100Object *object)
{
    delete object;
}
