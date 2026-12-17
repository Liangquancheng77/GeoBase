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



    // 速度：曲线在参数 t 处的导数长度，也就是参数走一点点时曲线上实际走了多远。
    static double speedAt(const BezierCurve& curve, double t, int& sqrtCount);

    // 左端点矩形法估弧长：每段拿起点速度当整段速度，段数由调用方给。
    static double arcLengthLeft(const BezierCurve& curve, int segments, int& sqrtCount);

    // 梯形法估弧长：每段用两端速度的平均，相邻段共用端点只算一次。
    static double arcLengthTrapezoid(const BezierCurve& curve, int segments, int& sqrtCount);

    // 复合 Simpson 法估弧长：每段取起点、中点、终点按 1 比 4 比 1 加权。
    static double arcLengthSimpson(const BezierCurve& curve, int segments, int& sqrtCount);

    // 误差降几倍：粗一档误差除以细一档误差，细档为 0 时返回 0 躲开除零。
    static double errorRatio(double coarse, double fine);



    // 一段上的 Simpson：只算 [a,b] 这一段的弧长，中点取两头的平均。
    static double simpsonOnInterval(const BezierCurve& curve, double a, double b, int& sqrtCount);

    // 弧长函数：从 0 到 t 用 segments 段复合 Simpson 估出来，是反查要用的正向函数。
    static double arcLengthTo(const BezierCurve& curve, double t, int segments, int& sqrtCount);

    // 自适应细分：粗估一次、细估两次，误差估计够了就接受，不够就把区间对半各自再来。
    static double adaptiveArcLength(const BezierCurve& curve, double a, double b, double tol,
        int maxDepth, int depth, int& splits, int& sqrtCount, int& deepest);

    // 曲率：一阶导叉二阶导的长度除以速度三次方，量曲线在 t 处弯得多厉害。
    static double curvatureAt(const BezierCurve& curve, double t, int& sqrtCount);

    // 二分反查：给定弧长，一半一半缩区间找参数，rounds 记走了几轮。
    static double parameterByBisect(const BezierCurve& curve, double target, int segments,
        double tol, int maxRounds, int& rounds, int& sqrtCount);

    // 牛顿反查：顺着弧长函数的斜率走，斜率就是速度，rounds 记走了几轮。
    static double parameterByNewton(const BezierCurve& curve, double target, int segments,
        double tol, int maxRounds, int& rounds, int& sqrtCount);

private:

	std::vector<Point3> m_controlPoints;

};
