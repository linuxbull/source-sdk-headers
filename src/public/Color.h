#pragma once

class Color
{
public:
	Color() { _color[0] = _color[1] = _color[2] = _color[3] = 0; }
	Color( int r, int g, int b, int a = 0 )
	{
		_color[0] = (unsigned char)r;
		_color[1] = (unsigned char)g;
		_color[2] = (unsigned char)b;
		_color[3] = (unsigned char)a;
	}

	int r() const	{ return _color[0]; }
	int g() const	{ return _color[1]; }
	int b() const	{ return _color[2]; }
	int a() const	{ return _color[3]; }

	// User-provided in the original; affects how Color is passed by value.
	Color &operator=( const Color &rhs )
	{
		for ( int i = 0; i < 4; ++i )
			_color[i] = rhs._color[i];
		return *this;
	}

private:
	unsigned char _color[4];
};
