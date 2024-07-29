#ifndef __VETOR_H
#define __VETOR_H

#include <math.h>

#define PI 3.1415926535897932

class Vector3
{
public:
	float x, y, z;

	Vector3( void )
	{
		x = y = z = 0.0;
	};

	Vector3( const float tx, const float ty, const float tz )
	{
		x = tx;
		y = ty;
		z = tz;
	};

//	construtor de copia
	Vector3( const Vector3& v )
	{
		this->x = v.x;
		this->y = v.y;
		this->z = v.z;
	};

    void setValor( const float tx, const float ty, const float tz )
	{
		x = tx;
		y = ty;
		z = tz;
	};

    //inicializacao de vetor
	void setValor(const Vector3 v)
	{
		x = v.x;
		y = v.y;
		z = v.z;
	};

//	Soma de vetores
	inline Vector3 operator + ( const Vector3 v )
	{
		Vector3 aux( x + v.x, y + v.y, z + v.z );
		return( aux );
	}

//	Subtracao de vetores
	inline Vector3 operator - ( const Vector3 v )
	{
		Vector3 aux( x - v.x, y - v.y, z - v.z );
		return( aux );
	}

//	Produto por escalar (float)
	inline Vector3 operator * ( const float s )
	{
		Vector3 aux( x * s, y * s, z * s );
		return( aux );
	}

//	Divisao por escalar
	inline Vector3  operator / ( const float s )
	{
		Vector3 aux( x / s, y / s, z / s );
		return( aux );
	}

//	Produto escalar
	inline float operator * ( const Vector3 v )
	{
		float aux = x * v.x + y * v.y + z * v.z;
		return( aux );
	}

//	Produto vetorial
	inline Vector3 operator ^ ( Vector3 v )
	{
		Vector3 aux( y * v.z - z * v.y,
			       z * v.x - x * v.z,
			       x * v.y - y * v.x );
		return( aux );
	}


//  norma do vetor
	float norma( void )
	{
		return (float)( sqrt( x * x + y * y + z * z ) );
	}

	float distancia( Vector3 v )
	{
		return( (*this - v).norma() );
	}

    Vector3 normalize(void) {
        float length = this->norma();
        if (length == 0.0f) {
            // Retornar um vetor nulo ou lidar com o caso de vetor zero de outra forma
            return Vector3(0.0f, 0.0f, 0.0f);
        }
        return (*this) / length;
    }

	//	normaliza o vetor
	Vector3 extende(float val)
	{
		return ((*this) * (val) );
	}

};

#endif
