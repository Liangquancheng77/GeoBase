#include "../include/GeoBase/BezierCurve.h"
#include <limits>

// de Casteljau算法求曲线上参数t处的点
Point3 BezierCurve::evaluate(double t) const {
	std::vector<Point3> points = m_controlPoints;
	int len = points.size();
	for (int k = 1; k < len; ++k)
	{
		for (int i = 0; i < len - k; ++i)
		{
			points[i] = points[i] * (1.0 - t) + points[i + 1] * t;
		}
	}

	return points[0];

}

// 升阶：增加一个控制点，曲线形状不变
void BezierCurve::elevateDegree() {
	//int len = m_controlPoints.size();
	//std::vector<Point3> newPoints(len + 1);
	//newPoints[0] = m_controlPoints[0];
	//newPoints[len] = m_controlPoints[len - 1];
	//for (size_t i = 1; i < len; i++)
	//{
	//	newPoints[i] = m_controlPoints[i - 1] * (i / (len + 1)) + m_controlPoints[i] * (1 - i * (len + 1));
	//}
	//m_controlPoints = std::move(newPoints);
	const int len = static_cast<int>(m_controlPoints.size());

	// 点太少，没法升阶，直接退出
	if (len < 2) return;

	// 多一个控制点；起点和终点原样复制
	std::vector<Point3> newPoints(len + 1);
	newPoints[0] = m_controlPoints[0];
	newPoints[len] = m_controlPoints[len - 1];

	// 用普通整数，不用只能装正数的类型
	for (int i = 1; i < len; ++i) {
		// 分母是 len，先转小数再除
		const double a = static_cast<double>(i) / len;
		newPoints[i] = m_controlPoints[i - 1] * a
			+ m_controlPoints[i] * (1.0 - a);
	}

	// 转交所有权，不复制一遍
	m_controlPoints = std::move(newPoints);
}

// 降阶（近似）
//void BezierCurve::reduceDegree() {
//
//}

// 分裂：在t处将曲线分成两条独立曲线
//std::pair<BezierCurve, BezierCurve> BezierCurve::split(double t) const {
//
//}

// 访问器
const std::vector<Point3>& BezierCurve::controlPoints() const {
	return m_controlPoints;
}

// 阶数 = 控制点数 - 1
size_t BezierCurve::degree() const {
	return m_controlPoints.size() - 1;
}

// 计算组合数 C(n,k) 用浮点避免整数溢出
double binomial(int n, int k) {
	if (k < 0 || k > n) return 0.0;
	if (k == 0 || k == n) return 1.0;
	double num = 1.0; // 分子
	double den = 1.0; // 分母
	for (int i = 0; i < k; ++i)
	{
		num *= n - i;
		den *= k - i;
	}
	return num / den;
}

// 直接计算伯恩斯坦多项式
Point3 BezierCurve::directBernstein(double t) const {
	Vector3 result;
	int len = m_controlPoints.size();
	int n = len - 1;
	for (int k = 0; k < len; ++k)
	{
		result = result + m_controlPoints[k] * binomial(n, k) * std::pow(t, k) * std::pow(1 - t, n - k);
	}
	return result;
}

// 曲线导数
Vector3 BezierCurve::derivative(double t) const {
	//int n = m_controlPoints.size() - 1;
	//if (n < 1) return Vector3(0, 0, 0);
	//std::vector<Point3> derivControlPoints(n);
	//for (int i = 0; i < n; ++i)
	//{
	//	derivControlPoints.push_back((m_controlPoints[i + 1] - m_controlPoints[i]) * n);
	//}
	//return BezierCurve(derivControlPoints).evaluate(t);

	const int n = static_cast<int>(m_controlPoints.size()) - 1;
	if (n < 1) return Vector3(0, 0, 0);

	// 原来写成 dp(n)：会先填进 n 个零点
	// 现在只预留空间，不填任何元素
	std::vector<Point3> dp;
	dp.reserve(n);

	for (int i = 0; i < n; ++i) {
		dp.push_back((m_controlPoints[i + 1] - m_controlPoints[i])
			* static_cast<double>(n));
	}
	return BezierCurve(dp).evaluate(t);

}


// 新增：用差分估切线

// 前向差分：只取 t 和 t+h 两个点，相减后除以步长。
Vector3 BezierCurve::tangentForward(const BezierCurve& curve, double t, double h) {
	Point3 atT = curve.evaluate(t);
	Point3 atTph = curve.evaluate(t + h);
	return (atTph - atT) / h;
}

// 中心差分：取 t-h 和 t+h 两个点，相减后除以 2h。
Vector3 BezierCurve::tangentCentral(const BezierCurve& curve, double t, double h) {
	Point3 atTmh = curve.evaluate(t - h);
	Point3 atTph = curve.evaluate(t + h);
	return (atTph - atTmh) / (2.0 * h);
}

// 按机器精度给建议步长：前向 h*=sqrt(eps)，中心 h*=eps^(1/3)。
double BezierCurve::suggestedStep(bool central) {
	double eps = std::numeric_limits<double>::epsilon();
	return central ? std::pow(eps, 1.0 / 3.0) : std::sqrt(eps);
}



// 速度：先取导数向量，再量它的长度，开方按第 10 天口径单独计数。
double BezierCurve::speedAt(const BezierCurve& curve, double t, int& sqrtCount) {
	Vector3 d = curve.derivative(t);
	double s = (d.x * d.x + d.y * d.y) + d.z * d.z;
	++sqrtCount;
	return std::sqrt(s);
}

// 左端点矩形法：n 段各取起点速度，段长乘这些速度之和；段数不合格直接给 0。
double BezierCurve::arcLengthLeft(const BezierCurve& curve, int segments, int& sqrtCount) {
	if (segments < 1) return 0.0;
	double h = 1.0 / segments;
	double sum = 0.0;
	for (int k = 0; k < segments; ++k) {
		sum = sum + speedAt(curve, k * h, sqrtCount);
	}
	return h * sum;
}

// 梯形法：两端速度各算半个，中间端点只算一次，段长乘加权和。
double BezierCurve::arcLengthTrapezoid(const BezierCurve& curve, int segments, int& sqrtCount) {
	if (segments < 1) return 0.0;
	double h = 1.0 / segments;
	double sum = 0.5 * speedAt(curve, 0.0, sqrtCount);
	for (int k = 1; k < segments; ++k) {
		sum = sum + speedAt(curve, k * h, sqrtCount);
	}
	sum = sum + 0.5 * speedAt(curve, 1.0, sqrtCount);
	return h * sum;
}

// 复合 Simpson：每段用起点、中点、终点按 1 比 4 比 1 加权，相邻段共用端点。
double BezierCurve::arcLengthSimpson(const BezierCurve& curve, int segments, int& sqrtCount) {
	if (segments < 1) return 0.0;
	double h = 1.0 / segments;
	double sum = 0.0;
	double f0 = speedAt(curve, 0.0, sqrtCount);
	for (int k = 0; k < segments; ++k) {
		double fm = speedAt(curve, (k + 0.5) * h, sqrtCount);
		double f1 = speedAt(curve, (k + 1) * h, sqrtCount);
		sum = sum + (f0 + 4.0 * fm + f1);
		f0 = f1;
	}
	return (h / 6.0) * sum;
}

// 误差降几倍：细档误差为 0 时返回 0，跟上几天算不动就清零是同一条规矩。
double BezierCurve::errorRatio(double coarse, double fine) {
	if (fine == 0.0) return 0.0;
	return coarse / fine;
}



// 一段上的 Simpson：起点、中点、终点按 1 比 4 比 1 加权，段长除以 6。
double BezierCurve::simpsonOnInterval(const BezierCurve& curve, double a, double b, int& sqrtCount) {
	double m = 0.5 * (a + b);
	double h = b - a;
	double f0 = speedAt(curve, a, sqrtCount);
	double fm = speedAt(curve, m, sqrtCount);
	double f1 = speedAt(curve, b, sqrtCount);
	return (h / 6.0) * ((f0 + 4.0 * fm) + f1);
}

// 弧长函数：把参数域缩到从 0 到 t，再跑 segments 段复合 Simpson。
double BezierCurve::arcLengthTo(const BezierCurve& curve, double t, int segments, int& sqrtCount) {
	if (segments < 1 || t <= 0.0) return 0.0;
	double h = t / segments;
	double sum = 0.0;
	double f0 = speedAt(curve, 0.0, sqrtCount);
	for (int k = 0; k < segments; ++k) {
		double fm = speedAt(curve, (k + 0.5) * h, sqrtCount);
		double f1 = speedAt(curve, (k + 1) * h, sqrtCount);
		sum = sum + ((f0 + 4.0 * fm) + f1);
		f0 = f1;
	}
	return (h / 6.0) * sum;
}

// 自适应细分：误差估计够了就收下并做一次补偿，不够就对半各自再来；首次调用 depth 传 0。
double BezierCurve::adaptiveArcLength(const BezierCurve& curve, double a, double b, double tol,
	int maxDepth, int depth, int& splits, int& sqrtCount, int& deepest) {
	double whole = simpsonOnInterval(curve, a, b, sqrtCount);
	double m = 0.5 * (a + b);
	double left = simpsonOnInterval(curve, a, m, sqrtCount);
	double right = simpsonOnInterval(curve, m, b, sqrtCount);
	double fine = left + right;
	double diff = fine - whole;
	if (depth > deepest) deepest = depth;
	if (depth >= maxDepth || std::fabs(diff) <= 15.0 * tol) {
		return fine + diff / 15.0;
	}
	++splits;
	double half = 0.5 * tol;
	double s = adaptiveArcLength(curve, a, m, half, maxDepth, depth + 1, splits, sqrtCount, deepest);
	s = s + adaptiveArcLength(curve, m, b, half, maxDepth, depth + 1, splits, sqrtCount, deepest);
	return s;
}

// 曲率：造一条低一阶的差控制点曲线，用它的一阶导与二阶导做叉积，长度除以速度三次方。
double BezierCurve::curvatureAt(const BezierCurve& curve, double t, int& sqrtCount) {
	const std::vector<Point3>& p = curve.controlPoints();
	int n = static_cast<int>(p.size()) - 1;
	std::vector<Point3> dp;
	dp.reserve(n);
	for (int i = 0; i < n; ++i) {
		dp.push_back((p[i + 1] - p[i]) * static_cast<double>(n));
	}
	BezierCurve first = BezierCurve(dp);
	Vector3 d1 = first.evaluate(t);
	Vector3 d2 = first.derivative(t);
	Vector3 c = d1.cross(d2);
	double num = c.length();
	++sqrtCount;
	double v = d1.length();
	++sqrtCount;
	if (v == 0.0) return 0.0;
	return num / (v * v * v);
}

// 二分反查：弧长随参数单调增加，中点试一次就能砍掉一半区间。
double BezierCurve::parameterByBisect(const BezierCurve& curve, double target, int segments,
	double tol, int maxRounds, int& rounds, int& sqrtCount) {
	if (segments < 1 || target <= 0.0) return 0.0;
	double lo = 0.0;
	double hi = 1.0;
	double t = 0.5;
	rounds = 0;
	for (int k = 1; k <= maxRounds; ++k) {
		t = 0.5 * (lo + hi);
		double s = arcLengthTo(curve, t, segments, sqrtCount);
		rounds = k;
		if (std::fabs(s - target) < tol) return t;
		if (s < target) lo = t;
		else hi = t;
	}
	return t;
}

// 牛顿反查：弧长函数的斜率就是速度，从当前差除以速度得出该往回挪多少。
double BezierCurve::parameterByNewton(const BezierCurve& curve, double target, int segments,
	double tol, int maxRounds, int& rounds, int& sqrtCount) {
	if (segments < 1 || target <= 0.0) return 0.0;
	double total = arcLengthTo(curve, 1.0, segments, sqrtCount);
	if (total == 0.0) return 0.0;
	double t = target / total;
	if (t > 1.0) t = 1.0;
	rounds = 0;
	for (int k = 1; k <= maxRounds; ++k) {
		double s = arcLengthTo(curve, t, segments, sqrtCount);
		double f = speedAt(curve, t, sqrtCount);
		rounds = k;
		double diff = s - target;
		if (std::fabs(diff) < tol) return t;
		if (f == 0.0) return t;
		t = t - diff / f;
		if (t < 0.0) t = 0.0;
		if (t > 1.0) t = 1.0;
	}
	return t;
}