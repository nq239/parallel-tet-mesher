#include <map>
#include <algorithm>
#include <math.h>
#include <vector>
#include <iostream>
#include "3DNgmesher.h"
#include <string>
#include <time.h>
#include <omp.h>
using namespace std;
namespace nglib
{
#include <nglib.h>
}


//数组排序，整个数组元素将按升序排序
void SortInt(int *v)
{
	if (v[0] > v[1])
	{
		v[0] ^= v[1];
		v[1] ^= v[0];
		v[0] ^= v[1];
	}
	if (v[1] > v[2])
	{
		v[1] ^= v[2];
		v[2] ^= v[1];
		v[1] ^= v[2];
	}
	if (v[0] > v[1])
	{
		v[0] ^= v[1];
		v[1] ^= v[0];
		v[0] ^= v[1];
	}
}
void sort3int(
	int *v)
{
	if (v[0] > v[1])
	{
		v[0] ^= v[1];
		v[1] ^= v[0];
		v[0] ^= v[1];
	}
	if (v[1] > v[2])
	{
		v[1] ^= v[2];
		v[2] ^= v[1];
		v[1] ^= v[2];
	}
	if (v[0] > v[1])
	{
		v[0] ^= v[1];
		v[1] ^= v[0];
		v[0] ^= v[1];
	}
}
void sort2int(
	int *v)
{
	if (v[1] > v[0])
	{
		v[0] ^= v[1];
		v[1] ^= v[0];
		v[0] ^= v[1];
	}
}

