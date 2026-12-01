#pragma once
#include "Vector3.h"
//#include "Plane.h"

struct Ray
{
	    Point3 origin;
		Vector3 direction; // 单位向量

		// 构造函数
		Ray(const Point3& origin, const Vector3& direction);

		// 计算射线在参数t处的点
		Point3 pointAt(double t) const;

		//// 射线与平面求交：判断射线是否与平面相交
		//bool intersect(const Plane& plane) const;

		// 用课本公式算二次方程里比较小的那个根：B 大时会相减，容易算错。
		static double quadraticSmallRootPlain(double a, double b, double c);

		// 改写后算同一个小根：先算不相减的大根，再用两根相乘等于 c/a 得到小根。
		static double quadraticSmallRootStable(double a, double b, double c);

		// 直接算 1 - cos(x)：x 很小时两个接近数相减，容易算错。
		static double oneMinusCosPlain(double x);

		// 改写后算同一个量：用半角公式 2*sin(x/2) 的平方，没有相减。
		static double oneMinusCosStable(double x);

};
