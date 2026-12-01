#pragma once
#include "Vector3.h"

class BezierCurve {

public:

	BezierCurve(std::vector<Point3> controlPoints) : m_controlPoints(controlPoints){}

	// de Casteljau算法求曲线上参数t处的点
	Point3 evaluate(double t) const;

	// 升阶：增加一个控制点，曲线形状不变
	void elevateDegree();

    // 降阶（近似）
    //void reduceDegree();

    // 分裂：在t处将曲线分成两条独立曲线
    //std::pair<BezierCurve, BezierCurve> split(double t) const;

    // 访问器
    const std::vector<Point3>& controlPoints() const;
    size_t degree() const;  // 阶数 = 控制点数 - 1


    // 直接计算伯恩斯坦多项式
    Point3 directBernstein(double t) const;

    // 曲线导数
    Vector3 derivative(double t) const;


    // 用前向差分估 t 处的切线：(B(t+h) - B(t)) / h，h 是步长。
    static Vector3 tangentForward(const BezierCurve& curve, double t, double h);

    // 用中心差分估 t 处的切线：(B(t+h) - B(t-h)) / (2h)，比前向少一阶截断误差。
    static Vector3 tangentCentral(const BezierCurve& curve, double t, double h);

    // 按机器精度给一个建议步长：前向用 sqrt(eps)，中心用 eps 的三次方根。
    static double suggestedStep(bool central);

private:

	std::vector<Point3> m_controlPoints;

};
