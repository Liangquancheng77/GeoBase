#include "../include/GeoBase/Ray.h"
#include <cassert>

// 构造函数
Ray::Ray(const Point3& origin, const Vector3& direction) : origin(origin), direction(direction.normalized()) {
	// 断言方向向量不能是零向量
	assert(direction.length() > 1e-9 && "Ray direction vector cannot be zero.");
}

// 计算射线在参数t处的点
Point3 Ray::pointAt(double t) const {
	return origin + direction * t;
}

// 射线与平面求交：判断射线是否与平面相交
//bool Ray::intersect(const Plane& plane) const {
//	double  denom = direction.dot(plane.normal);
//	if (std::abs(denom) < EPS_ABS) {
//		return false; // 射线与平面平行或者在平面上，无有效交点
//	}
//
//	double t = (plane.origin - origin).dot(plane.normal) / denom;
//	return t - EPS_ABS >= 0; // 只考虑射线前方的交点
//
//}

// 新增：会相减的公式，和改写后的公式 =====
// 用课本公式算二次方程里比较小的那个根：B 大时会相减，容易算错。
double Ray::quadraticSmallRootPlain(double a, double b, double c) {
    double d = b * b - 4.0 * a * c;
    if (d < 0.0) return 0.0;
    double s = std::sqrt(d);
    double r1 = (-b + s) / (2.0 * a);
    double r2 = (-b - s) / (2.0 * a);
    return std::fabs(r1) < std::fabs(r2) ? r1 : r2;
}

// 改写后算同一个小根：先算不相减的大根，再用两根相乘等于 c/a 得到小根。
double Ray::quadraticSmallRootStable(double a, double b, double c) {
    double d = b * b - 4.0 * a * c;
    if (d < 0.0) return 0.0;
    double s = std::sqrt(d);
    double q = -0.5 * (b + (b >= 0.0 ? s : -s));
    if (q == 0.0) return 0.0;
    double r1 = q / a;
    double r2 = c / q;
    return std::fabs(r1) < std::fabs(r2) ? r1 : r2;
}

// 直接算 1 - cos(x)：x 很小时两个接近数相减，容易算错。
double Ray::oneMinusCosPlain(double x) {
    return 1.0 - std::cos(x);
}

// 改写后算同一个量：用半角公式 2*sin(x/2) 的平方，没有相减。
double Ray::oneMinusCosStable(double x) {
    double h = std::sin(0.5 * x);
    return 2.0 * h * h;
}