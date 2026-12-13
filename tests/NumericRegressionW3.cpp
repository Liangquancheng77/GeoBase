#define _CRT_SECURE_NO_WARNINGS
#pragma execution_character_set("utf-8")
#include <gtest/gtest.h>

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>
#include <limits>

#include "../include/GeoBase/Common.h"
#include "../include/GeoBase/Vector3.h"
#include "../include/GeoBase/Matrix3.h"



// 第三周 Day15 到 Day21 共用这一个命名空间，每天只往末尾追加。
namespace d15 {

    // 真线的两个系数：第一列放大 2 倍后，直线 2 加 3 乘 x 写成 2 乘 c0 加 2 乘 x 乘 c1。
    double exactC0() { return 1.0; }

    // 真线的第二个系数，和 exactC0 一起当今天的独立尺子。
    double exactC1() { return 1.5; }

    // 两个系数里差得最多的那个，当今天的误差尺子；第三格是工具列，不看。
    double coeffError(const Vector3& c) {
        double e0 = std::fabs(c.x - exactC0());
        double e1 = std::fabs(c.y - exactC1());
        return (e0 > e1) ? e0 : e1;
    }

    // 2 乘 2 的行和口径条件数：第 4 天那把尺子，只把尺寸缩到 2 乘 2。
    double cond2x2(const Matrix3& m) {
        double n0 = std::fabs(m.m[0][0]) + std::fabs(m.m[0][1]);
        double n1 = std::fabs(m.m[1][0]) + std::fabs(m.m[1][1]);
        double norm = (n0 > n1) ? n0 : n1;
        double det = m.m[0][0] * m.m[1][1] - m.m[0][1] * m.m[1][0];
        double i0 = std::fabs(m.m[1][1] / det) + std::fabs(m.m[0][1] / det);
        double i1 = std::fabs(m.m[1][0] / det) + std::fabs(m.m[0][0] / det);
        double inv = (i0 > i1) ? i0 : i1;
        return norm * inv;
    }

    // 造正规方程的左上 2 乘 2，交给条件数尺子量。
    Matrix3 normalTwo(const Matrix3& a) {
        Matrix3 G = a * a.transpose();
        Matrix3 two;
        two.m[0][0] = G.m[0][0]; two.m[0][1] = G.m[0][1]; two.m[0][2] = 0.0;
        two.m[1][0] = G.m[1][0]; two.m[1][1] = G.m[1][1]; two.m[1][2] = 0.0;
        two.m[2][0] = 0.0; two.m[2][1] = 0.0; two.m[2][2] = 1.0;
        return two;
    }

    // 取 r 的左上 2 乘 2，第三行第三列补 1，免得条件数尺子碰到零行列。
    Matrix3 upperTwo(const Matrix3& r) {
        Matrix3 two;
        two.m[0][0] = r.m[0][0]; two.m[0][1] = r.m[0][1]; two.m[0][2] = 0.0;
        two.m[1][0] = 0.0; two.m[1][1] = r.m[1][1]; two.m[1][2] = 0.0;
        two.m[2][0] = 0.0; two.m[2][1] = 0.0; two.m[2][2] = 1.0;
        return two;
    }

    // 打印两个系数和误差，六个检查题共用一行输出格式。
    void showCoeff(const char* tag, const Vector3& c, long long ops) {
        std::cout << tag << " c0 = " << std::setprecision(17) << c.x
            << " c1 = " << c.y << " err = " << coeffError(c)
            << " ops = " << ops << std::endl;
    }

} // namespace d15// 第一题：核对设计方向、观测值、真解和那把能手算的残差尺子。
TEST(Day15LeastSquares, DesignAndExactRuler) {
    const double eps = 1e-4;
    const double noise = 1e-6;
    Matrix3 a = Matrix3::lineDesign(eps);
    Vector3 b = Matrix3::lineObservations(eps, noise);
    // 第一行是常数项方向，第二行是横坐标方向，第三行与前两行都垂直。
    EXPECT_NEAR(a.m[0][0], 2.0, 1e-15);
    EXPECT_NEAR(a.m[1][2], 2.0004, 1e-12);
    EXPECT_NEAR(a.m[2][0] * a.m[0][0] + a.m[2][1] * a.m[0][1] + a.m[2][2] * a.m[0][2], 0.0, 1e-18);
    EXPECT_NEAR(b.x, 4.999999, 1e-12);
    EXPECT_NEAR(b.z, 5.000599, 1e-12);
    // 真解代回去，残差平方和应当是 6 乘噪声的平方，即 6e-12。
    Vector3 truth = Vector3(d15::exactC0(), d15::exactC1(), 0.0);
    EXPECT_NEAR(Matrix3::lineResidualSum(a, b, truth), 6e-12, 1e-18);
    std::cout << "D15 design: residual of truth = "
        << Matrix3::lineResidualSum(a, b, truth) << std::endl;
}

// 第二题：第一条路在难算数据上明显掉有效位数，并核对它自己的 8 笔乘除。
TEST(Day15LeastSquares, NormalEquationLosesDigits) {
    const double eps = 1e-4;
    const double noise = 1e-6;
    Matrix3 a = Matrix3::lineDesign(eps);
    Vector3 b = Matrix3::lineObservations(eps, noise);
    long long ops = 0;
    Vector3 c = Matrix3::fitLineByNormalEquation(a, b, ops);
    d15::showCoeff("D15 normal", c, ops);
    EXPECT_EQ(ops, 8);
    EXPECT_GT(d15::coeffError(c), 1e-8);
    EXPECT_NEAR(Matrix3::lineResidualSum(a, b, c), 6e-12, 1e-17);
}

// 第三题：第二条路把误差压回机器精度附近，并核对 31 加 3 的 34 笔乘除。
TEST(Day15LeastSquares, QRStaysAccurate) {
    const double eps = 1e-4;
    const double noise = 1e-6;
    Matrix3 a = Matrix3::lineDesign(eps);
    Vector3 b = Matrix3::lineObservations(eps, noise);
    long long ops = 0;
    Vector3 c = Matrix3::fitLineByQR(a, b, ops);
    d15::showCoeff("D15 qr", c, ops);
    EXPECT_EQ(ops, 34);
    EXPECT_LT(d15::coeffError(c), 1e-10);
    EXPECT_NEAR(Matrix3::lineResidualSum(a, b, c), 6e-12, 1e-17);
}

// 第四题：两条路摆在同一张表上，并把「难算程度被平方放大」量出来。
TEST(Day15LeastSquares, TwoPathsAndSquaredCondition) {
    const double eps = 1e-4;
    const double noise = 1e-6;
    Matrix3 a = Matrix3::lineDesign(eps);
    Vector3 b = Matrix3::lineObservations(eps, noise);
    long long on = 0;
    long long oq = 0;
    Vector3 cn = Matrix3::fitLineByNormalEquation(a, b, on);
    Vector3 cq = Matrix3::fitLineByQR(a, b, oq);
    double en = d15::coeffError(cn);
    double eq = d15::coeffError(cq);
    std::cout << "D15 compare: normal = " << en << " qr = " << eq
        << " ratio = " << en / eq << std::endl;
    EXPECT_GT(en / eq, 1e4);
    // 用第 13 天的分解量 r，和第 4 天同口径的 2 乘 2 条件数尺子核对平方关系。
    Matrix3 q;
    Matrix3 r;
    long long tmp = 0;
    Matrix3::householderQR(a, q, r, tmp);
    double cg = d15::cond2x2(d15::normalTwo(a));
    double cr = d15::cond2x2(d15::upperTwo(r));
    std::cout << "D15 cond: G = " << cg << " r = " << cr
        << " r squared = " << cr * cr << std::endl;
    EXPECT_NEAR(cr * cr / cg, 1.0, 1e-3);
    EXPECT_NEAR(Matrix3::lowerTriangleResidual(r), 0.0, 1e-14);
}

// 第五题：把横坐标挤在一起的程度从 1e-2 扫到 1e-5，看误差怎么长大。
TEST(Day15LeastSquares, EpsScan) {
    const double noise = 1e-6;
    double epss[4] = { 1e-2, 1e-3, 1e-4, 1e-5 };
    for (int k = 0; k < 4; ++k) {
        Matrix3 a = Matrix3::lineDesign(epss[k]);
        Vector3 b = Matrix3::lineObservations(epss[k], noise);
        long long on = 0;
        long long oq = 0;
        Vector3 cn = Matrix3::fitLineByNormalEquation(a, b, on);
        Vector3 cq = Matrix3::fitLineByQR(a, b, oq);
        std::cout << "D15 eps = " << epss[k]
            << " normal = " << d15::coeffError(cn)
            << " qr = " << d15::coeffError(cq) << std::endl;
        // 前三档 QR 路都贴着真解；最后一档两条都被舍入淹没，不写成单调结论。
        if (k < 3) EXPECT_GT(d15::coeffError(cn) / d15::coeffError(cq), 50.0);
    }
}

// 第六题：两条路系数差很多，但给出的线几乎是同一条；再用第 4 天的尺子交叉看 G。
TEST(Day15ThirdWeek, TwoPathsAgreeOnTheLine) {
    const double eps = 1e-4;
    const double noise = 1e-6;
    Matrix3 a = Matrix3::lineDesign(eps);
    Vector3 b = Matrix3::lineObservations(eps, noise);
    long long on = 0;
    long long oq = 0;
    Vector3 cn = Matrix3::fitLineByNormalEquation(a, b, on);
    Vector3 cq = Matrix3::fitLineByQR(a, b, oq);
    // 三个点的预测值逐点比，差得最多的那个也不该超过 1e-6 量级。
    Matrix3 A = a.transpose();
    for (int i = 0; i < 3; ++i) {
        double pn = A.m[i][0] * cn.x + A.m[i][1] * cn.y;
        double pq = A.m[i][0] * cq.x + A.m[i][1] * cq.y;
        EXPECT_NEAR(pn, pq, 1e-6);
    }
    Matrix3 G = a * a.transpose();
    std::cout << "D15 cond of full G (Day04 ruler) = "
        << Matrix3::conditionNumberByRowSum(G) << std::endl;
    EXPECT_GT(Matrix3::conditionNumberByRowSum(G), 1e8);
}


namespace d16 {

    // 手算主方向：三个分量都一样，长度是 1，就是 (1,1,1) 除以根号 3。
    Vector3 handDirection() {
        double t = 1.0 / std::sqrt(3.0);
        return Vector3(t, t, t);
    }

    // 手算垂直方向：与 (1,1,1) 点积为 0，长度也是 1，用来验幂法的边界。
    Vector3 perpendicularDirection() {
        double t = 1.0 / std::sqrt(6.0);
        return Vector3(2.0 * t, -t, -t);
    }

    // 手算收敛比：第二大的倍数除以最大的倍数，越接近 1 收敛越慢。
    double handRatio(double diag, double off) {
        return (diag - off) / (diag + 2.0 * off);
    }

    // 只做一轮「乘矩阵再归一化」，交回新方向；不调今天的产品函数，是独立的逐轮尺子。
    Vector3 oneRound(const Matrix3& a, const Vector3& unit, long long& ops, int& sqrtCount) {
        ops = 0;
        sqrtCount = 0;
        double u[3] = { unit.x, unit.y, unit.z };
        double y[3] = { 0.0, 0.0, 0.0 };
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                y[i] = y[i] + a.m[i][j] * u[j];
                ++ops;
            }
        }
        double s = 0.0;
        for (int i = 0; i < 3; ++i) {
            s = s + y[i] * y[i];
            ++ops;
        }
        double L = std::sqrt(s);
        ++sqrtCount;
        for (int i = 0; i < 3; ++i) {
            y[i] = y[i] / L;
            ++ops;
        }
        return Vector3(y[0], y[1], y[2]);
    }

    // 量两根方向是不是同一根（允许整根反号）：点积的绝对值接近 1 即可。
    double directionAgreement(const Vector3& x, const Vector3& y) {
        double d = x.x * y.x + x.y * y.y + x.z * y.z;
        return std::fabs(d);
    }

    // 量一根方向离手算主方向有多远：与手算方向点积的绝对值离 1 差多少。
    double directionError(const Vector3& x) {
        Vector3 h = handDirection();
        double d = std::fabs(x.x * h.x + x.y * h.y + x.z * h.z);
        return std::fabs(d - 1.0);
    }

} // namespace d16

// 第一题：先核对矩阵本身和几把能手算的尺子，这一题不跑今天的幂法。
TEST(Day16Power, HandRulersFirst) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    // 对角 5、其余 2；行列式 81、迹 15、行和范数 9、条件数 11 除以 3。
    EXPECT_NEAR(a.m[0][0], 5.0, 1e-15);
    EXPECT_NEAR(a.m[0][2], 2.0, 1e-15);
    EXPECT_NEAR(a.determinant(), 81.0, 1e-12);
    EXPECT_NEAR(a.m[0][0] + a.m[1][1] + a.m[2][2], 15.0, 1e-15);
    EXPECT_NEAR(Matrix3::rowSumNorm(a), 9.0, 1e-15);
    EXPECT_NEAR(Matrix3::conditionNumberByRowSum(a), 11.0 / 3.0, 1e-12);
    // 主方向被拉长 9 倍；与它垂直的方向只被拉长 3 倍。
    Vector3 u = d16::handDirection();
    Vector3 v = d16::perpendicularDirection();
    long long o1 = 0;
    long long o2 = 0;
    EXPECT_NEAR(Matrix3::handDominantValue(5.0, 2.0), 9.0, 1e-15);
    EXPECT_NEAR(Matrix3::stretchFactor(a, u, o1), 9.0, 1e-12);
    EXPECT_NEAR(Matrix3::stretchFactor(a, v, o2), 3.0, 1e-12);
    EXPECT_EQ(o1, 12);
    EXPECT_EQ(o2, 12);
    // 主方向满足「方向不变只被拉长」，残差接近 0；拿 9 去量垂直方向差得远。
    long long o3 = 0;
    EXPECT_NEAR(Matrix3::eigenResidual(a, u, 9.0, o3), 0.0, 1e-13);
    EXPECT_GT(Matrix3::eigenResidual(a, v, 9.0, o3), 4.8);
    std::cout << "D16 hand rulers: det = " << a.determinant()
        << " dominant = " << Matrix3::handDominantValue(5.0, 2.0) << std::endl;
}

// 第二题：从 (2,3,4) 一遍遍相乘，核对轮数、倍数、方向、乘除笔数与开方次数。
TEST(Day16Power, ConvergesToDominantDirection) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    Vector3 guess = Vector3(2.0, 3.0, 4.0);
    Vector3 dir = Vector3(0.0, 0.0, 0.0);
    double value = 0.0;
    long long ops = 0;
    int sq = 0;
    int rounds = Matrix3::powerIteration(a, guess, dir, value, 1e-10, 200, ops, sq);
    EXPECT_EQ(rounds, 21);
    EXPECT_NEAR(value, 9.0, 1e-12);
    EXPECT_LT(d16::directionError(dir), 1e-9);
    EXPECT_EQ(ops, 333);
    EXPECT_EQ(sq, 22);
    long long ro = 0;
    EXPECT_NEAR(Matrix3::eigenResidual(a, dir, value, ro), 0.0, 1e-8);
    std::cout << "D16 power: rounds = " << rounds << " value = " << value
        << " ops = " << ops << " sqrt = " << sq << std::endl;
}

// 第三题：逐轮量倍数，确认它从 8.586 一路爬到 9，每轮都比上一轮更接近。
TEST(Day16Power, StretchClimbsEveryRound) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    // 尺子只做一轮乘矩阵再归一化，不调今天的产品函数。
    Vector3 cur = Vector3(2.0, 3.0, 4.0);
    double L = std::sqrt(cur.x * cur.x + cur.y * cur.y + cur.z * cur.z);
    cur = cur / L;
    long long so = 0;
    double prev = Matrix3::stretchFactor(a, cur, so);
    EXPECT_NEAR(prev, 8.586206896551724, 1e-12);
    for (int k = 0; k < 5; ++k) {
        long long ro = 0;
        int sq = 0;
        Vector3 nxt = d16::oneRound(a, cur, ro, sq);
        long long vo = 0;
        double now = Matrix3::stretchFactor(a, nxt, vo);
        EXPECT_GT(now, prev);
        EXPECT_LE(now, 9.0 + 1e-12);
        cur = nxt;
        prev = now;
    }
    std::cout << "D16 first five rounds climb from 8.586 to " << prev << std::endl;
}

// 第四题：次大倍数挨着主倍数时收敛慢，用第二个矩阵核对 115 轮和 9.5 倍。
TEST(Day16Power, GapDecidesSpeed) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    Matrix3 c = Matrix3::stretchMatrix(8.5, 0.5);
    Vector3 guess = Vector3(2.0, 3.0, 4.0);
    Vector3 dira = Vector3(0.0, 0.0, 0.0);
    Vector3 dirc = Vector3(0.0, 0.0, 0.0);
    double va = 0.0;
    double vc = 0.0;
    long long oa = 0;
    long long oc = 0;
    int sa = 0;
    int sc = 0;
    int ra = Matrix3::powerIteration(a, guess, dira, va, 1e-10, 200, oa, sa);
    int rc = Matrix3::powerIteration(c, guess, dirc, vc, 1e-10, 200, oc, sc);
    EXPECT_EQ(ra, 21);
    EXPECT_EQ(rc, 115);
    EXPECT_GT(rc, ra);
    EXPECT_NEAR(vc, 9.5, 1e-12);
    EXPECT_NEAR(Matrix3::handDominantValue(8.5, 0.5), 9.5, 1e-15);
    EXPECT_GT(d16::handRatio(8.5, 0.5), d16::handRatio(5.0, 2.0));
    // 第二个矩阵自己的手算尺子：行列式 608 等于 9.5 乘 8 乘 8，条件数 1.25。
    EXPECT_NEAR(c.determinant(), 608.0, 1e-9);
    EXPECT_NEAR(Matrix3::conditionNumberByRowSum(c), 1.25, 1e-12);
    EXPECT_EQ(oc, 1743);
    EXPECT_EQ(sc, 116);
    std::cout << "D16 ratio 0.333 -> " << ra << " rounds, 0.842 -> " << rc << " rounds" << std::endl;
}

// 第五题：起点若与主方向垂直，幂法看不到主方向，1 轮就停在 3 倍，明确报出边界。
TEST(Day16Power, PerpendicularGuessMisses) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    Vector3 v = d16::perpendicularDirection();
    Vector3 dir = Vector3(0.0, 0.0, 0.0);
    double value = 0.0;
    long long ops = 0;
    int sq = 0;
    int rounds = Matrix3::powerIteration(a, v, dir, value, 1e-10, 200, ops, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_NEAR(value, 3.0, 1e-12);
    EXPECT_LT(value, 8.0);
    EXPECT_NEAR(d16::directionAgreement(dir, v), 1.0, 1e-12);
    EXPECT_EQ(ops, 33);
    EXPECT_EQ(sq, 2);
    std::cout << "D16 perpendicular start only reaches " << value << std::endl;
}

// 第六题：换三个都不垂直的起点，都收敛到同一根方向和同一个 9 倍。
TEST(Day16Power, DifferentGuessesSameDominant) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    Vector3 g1 = Vector3(2.0, 3.0, 4.0);
    Vector3 g2 = Vector3(3.0, 5.0, 7.0);
    Vector3 g3 = Vector3(2.0, 4.0, 5.0);
    for (int k = 0; k < 3; ++k) {
        Vector3 g = Vector3(0.0, 0.0, 0.0);
        if (k == 0) g = g1;
        if (k == 1) g = g2;
        if (k == 2) g = g3;
        Vector3 dir = Vector3(0.0, 0.0, 0.0);
        double val = 0.0;
        long long ops = 0;
        int sq = 0;
        int rounds = Matrix3::powerIteration(a, g, dir, val, 1e-10, 200, ops, sq);
        EXPECT_GT(rounds, 0);
        EXPECT_NEAR(val, 9.0, 1e-12);
        EXPECT_LT(d16::directionError(dir), 1e-9);
    }
    std::cout << "D16 three starts all reach 9 and the same direction" << std::endl;
}



namespace d17 {

    // 造四个三维点：中心刚好在原点，x 与 y 摊得开，z 只上下各 1，像一层薄云。
    void fourPoints(Vector3 pts[4]) {
        pts[0] = Vector3(3.0, 1.0, 1.0);
        pts[1] = Vector3(-3.0, -1.0, 1.0);
        pts[2] = Vector3(1.0, 3.0, -1.0);
        pts[3] = Vector3(-1.0, -3.0, -1.0);
    }

    // 手算主方向：点云最分散的那根，xy 平面对角线方向，长度调成 1。
    Vector3 handMainDirection() {
        double t = 1.0 / std::sqrt(2.0);
        return Vector3(t, t, 0.0);
    }

    // 手算次方向：与主方向垂直、也在 xy 平面内，长度调成 1。
    Vector3 handSecondDirection() {
        double t = 1.0 / std::sqrt(2.0);
        return Vector3(t, -t, 0.0);
    }

    // 手算法向：z 轴方向，是点云最不分散的那根，也就是拟合平面的法向。
    Vector3 handNormal() {
        return Vector3(0.0, 0.0, 1.0);
    }

    // 把方向矩阵的第 j 列取成一根三维方向，方便交给第 16 天的尺子量。
    Vector3 column(const Matrix3& v, int j) {
        return Vector3(v.m[0][j], v.m[1][j], v.m[2][j]);
    }

    // 量两根方向是不是同一根：点积的绝对值接近 1 就是，允许整根反号。
    double directionAgreement(const Vector3& x, const Vector3& y) {
        double d = (x.x * y.x + x.y * y.y) + x.z * y.z;
        return std::fabs(d);
    }

} // namespace d17

// 第一题：先核对点云、散布矩阵和手算尺子，这一题不跑今天的旋转分解。
TEST(Day17Jacobi, HandRulersFirst) {
    Vector3 pts[4];
    d17::fourPoints(pts);
    Matrix3 c = Matrix3::scatterFromPoints(pts, 4);
    // 四点中心在原点，散布矩阵 C = 〔5 3 0；3 5 0；0 0 1〕。
    EXPECT_NEAR(c.m[0][0], 5.0, 1e-15);
    EXPECT_NEAR(c.m[0][1], 3.0, 1e-15);
    EXPECT_NEAR(c.m[0][2], 0.0, 1e-15);
    EXPECT_NEAR(c.m[2][2], 1.0, 1e-15);
    EXPECT_NEAR(c.determinant(), 16.0, 1e-12);
    EXPECT_NEAR(c.m[0][0] + c.m[1][1] + c.m[2][2], 11.0, 1e-15);
    EXPECT_NEAR(Matrix3::rowSumNorm(c), 8.0, 1e-15);
    EXPECT_NEAR(Matrix3::conditionNumberByRowSum(c), 8.0, 1e-12);
    EXPECT_NEAR(Matrix3::offDiagonalMax(c), 3.0, 1e-15);
    // 手算三根方向和三个倍数，用第 16 天现成的两把尺子独立量一遍。
    long long o = 0;
    Vector3 u1 = d17::handMainDirection();
    Vector3 u2 = d17::handSecondDirection();
    Vector3 n3 = d17::handNormal();
    EXPECT_NEAR(Matrix3::stretchFactor(c, u1, o), 8.0, 1e-12);
    EXPECT_NEAR(Matrix3::stretchFactor(c, u2, o), 2.0, 1e-12);
    EXPECT_NEAR(Matrix3::stretchFactor(c, n3, o), 1.0, 1e-12);
    EXPECT_NEAR(Matrix3::eigenResidual(c, u1, 8.0, o), 0.0, 1e-12);
    EXPECT_NEAR(Matrix3::eigenResidual(c, u2, 2.0, o), 0.0, 1e-12);
    EXPECT_NEAR(Matrix3::eigenResidual(c, n3, 1.0, o), 0.0, 1e-12);
    std::cout << "D17 hand rulers: det = " << c.determinant()
        << " off = " << Matrix3::offDiagonalMax(c) << std::endl;
}

// 第二题：只转一次，核对 45 度、非对角归零、对角变成 2 和 8、开方两次。
TEST(Day17Jacobi, OneRotationKillsOffDiagonal) {
    Vector3 pts[4];
    d17::fourPoints(pts);
    Matrix3 w = Matrix3::scatterFromPoints(pts, 4);
    Matrix3 v;
    v.setIdentity();
    int sq = 0;
    Matrix3::rotatePair(w, v, 0, 1, sq);
    EXPECT_EQ(sq, 2);
    EXPECT_NEAR(w.m[0][1], 0.0, 1e-15);
    EXPECT_NEAR(w.m[0][0], 2.0, 1e-12);
    EXPECT_NEAR(w.m[1][1], 8.0, 1e-12);
    EXPECT_NEAR(w.m[2][2], 1.0, 1e-12);
    EXPECT_NEAR(Matrix3::offDiagonalMax(w), 0.0, 1e-15);
    // 方向矩阵两列正好对应 45 度旋转后的两根手算方向。
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 0), d17::handSecondDirection()), 1.0, 1e-12);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 1), d17::handMainDirection()), 1.0, 1e-12);
    std::cout << "D17 one rotation: c = s = " << std::sqrt(0.5)
        << " sqrt = " << sq << std::endl;
}

// 第三题：跑主函数，核对 1 轮、2 次开方、三个倍数 8 和 2 和 1、三根方向。
TEST(Day17Jacobi, FullDecompositionOfPointCloud) {
    Vector3 pts[4];
    d17::fourPoints(pts);
    Matrix3 c = Matrix3::scatterFromPoints(pts, 4);
    Matrix3 v;
    double vals[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::symmetricEigen(c, v, vals, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_EQ(sq, 2);
    EXPECT_NEAR(vals[0], 8.0, 1e-12);
    EXPECT_NEAR(vals[1], 2.0, 1e-12);
    EXPECT_NEAR(vals[2], 1.0, 1e-12);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 0), d17::handMainDirection()), 1.0, 1e-12);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 1), d17::handSecondDirection()), 1.0, 1e-12);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 2), d17::handNormal()), 1.0, 1e-12);
    // 最大那根是主方向，最小那根是法向；第 16 天幂法只能给最大那根。
    EXPECT_GT(vals[0], vals[2]);
    long long o = 0;
    EXPECT_NEAR(Matrix3::eigenResidual(c, d17::column(v, 0), vals[0], o), 0.0, 1e-12);
    EXPECT_NEAR(Matrix3::eigenResidual(c, d17::column(v, 2), vals[2], o), 0.0, 1e-12);
    std::cout << "D17 cloud: rounds = " << rounds << " values = "
        << vals[0] << " " << vals[1] << " " << vals[2] << std::endl;
}

// 第四题：把方向和倍数乘回去还原原矩阵，再核对行列式与迹这两把独立尺子。
TEST(Day17Jacobi, ReconstructOriginalMatrix) {
    Vector3 pts[4];
    d17::fourPoints(pts);
    Matrix3 c = Matrix3::scatterFromPoints(pts, 4);
    Matrix3 v;
    double vals[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::symmetricEigen(c, v, vals, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_LT(Matrix3::reconstructionResidual(c, v, vals), 1e-12);
    // 三个倍数相乘等于行列式 16，相加等于迹 11；这两把尺子不靠今天的函数。
    EXPECT_NEAR(vals[0] * vals[1] * vals[2], 16.0, 1e-12);
    EXPECT_NEAR(vals[0] + vals[1] + vals[2], 11.0, 1e-12);
    // 三根方向两两垂直。
    Vector3 c0 = d17::column(v, 0);
    Vector3 c1 = d17::column(v, 1);
    Vector3 c2 = d17::column(v, 2);
    EXPECT_NEAR(c0.x * c1.x + c0.y * c1.y + c0.z * c1.z, 0.0, 1e-12);
    EXPECT_NEAR(c0.x * c2.x + c0.y * c2.y + c0.z * c2.z, 0.0, 1e-12);
    EXPECT_NEAR(c1.x * c2.x + c1.y * c2.y + c1.z * c2.z, 0.0, 1e-12);
    std::cout << "D17 reconstruct error = "
        << Matrix3::reconstructionResidual(c, v, vals) << std::endl;
}

// 第五题：同一个矩阵上，第 16 天幂法只给一根最大方向，今天给三根含法向。
TEST(Day17Jacobi, PowerMethodGivesOnlyOneDirection) {
    Vector3 pts[4];
    d17::fourPoints(pts);
    Matrix3 c = Matrix3::scatterFromPoints(pts, 4);
    Vector3 dir = Vector3(0.0, 0.0, 0.0);
    double value = 0.0;
    long long ops = 0;
    int sqp = 0;
    int pr = Matrix3::powerIteration(c, Vector3(2.0, 3.0, 4.0), dir, value, 1e-10, 200, ops, sqp);
    EXPECT_EQ(pr, 16);
    EXPECT_NEAR(value, 8.0, 1e-10);
    EXPECT_NEAR(d17::directionAgreement(dir, d17::handMainDirection()), 1.0, 1e-9);
    // 幂法给出的方向和法向几乎垂直：它拿不到最小倍数那根。
    EXPECT_LT(d17::directionAgreement(dir, d17::handNormal()), 1e-9);
    Matrix3 v;
    double vals[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::symmetricEigen(c, v, vals, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 2), d17::handNormal()), 1.0, 1e-12);
    std::cout << "D17 power gives one direction, rotations give three" << std::endl;
}

// 第六题：换第 16 天九个格子全非零的矩阵，要转好几轮，核对 9、3、3 和重建残差。
TEST(Day17Jacobi, SeveralRoundsForFullMatrix) {
    Matrix3 a = Matrix3::stretchMatrix(5.0, 2.0);
    Matrix3 v;
    double vals[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::symmetricEigen(a, v, vals, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 2);
    EXPECT_EQ(sq, 4);
    EXPECT_NEAR(vals[0], 9.0, 1e-12);
    EXPECT_NEAR(vals[1], 3.0, 1e-12);
    EXPECT_NEAR(vals[2], 3.0, 1e-12);
    EXPECT_NEAR(a.determinant(), 81.0, 1e-9);
    EXPECT_NEAR(vals[0] * vals[1] * vals[2], 81.0, 1e-9);
    EXPECT_NEAR(vals[0] + vals[1] + vals[2], 15.0, 1e-12);
    EXPECT_LT(Matrix3::reconstructionResidual(a, v, vals), 1e-12);
    // 主方向和手算的 (1,1,1) 除以根号 3 是同一根。
    double t = 1.0 / std::sqrt(3.0);
    Vector3 hand = Vector3(t, t, t);
    EXPECT_NEAR(d17::directionAgreement(d17::column(v, 0), hand), 1.0, 1e-12);
    std::cout << "D17 full matrix: rounds = " << rounds
        << " sqrt = " << sq << " values = "
        << vals[0] << " " << vals[1] << " " << vals[2] << std::endl;
}


namespace d18 {

    // 造今天的主例子：一个非对称的三维变换，九个格子都是整数。
    Matrix3 mainMatrix() {
        Matrix3 a = Matrix3(0.0);
        a.m[0][0] = 4.0;  a.m[0][1] = -3.0; a.m[0][2] = 0.0;
        a.m[1][0] = 6.0;  a.m[1][1] = 8.0;  a.m[1][2] = 0.0;
        a.m[2][0] = 0.0;  a.m[2][1] = 0.0;  a.m[2][2] = 2.0;
        return a;
    }

    // 造对照例子：对称，但直接分解会出现负倍数。
    Matrix3 signedMatrix() {
        Matrix3 b = Matrix3(0.0);
        b.m[0][0] = 1.0;  b.m[0][1] = 2.0;  b.m[0][2] = 0.0;
        b.m[1][0] = 2.0;  b.m[1][1] = 1.0;  b.m[1][2] = 0.0;
        b.m[2][0] = 0.0;  b.m[2][1] = 0.0;  b.m[2][2] = -2.0;
        return b;
    }

    // 造秩亏边界：主例子第三行第三列改成 0，第三个拉伸倍数就是 0。
    Matrix3 rankDeficientMatrix() {
        Matrix3 r = mainMatrix();
        r.m[2][2] = 0.0;
        return r;
    }

    // 取方向矩阵的第 j 列，当成一根三维方向。
    Vector3 column(const Matrix3& m, int j) {
        return Vector3(m.m[0][j], m.m[1][j], m.m[2][j]);
    }

    // 量两根方向是不是同一根：点积绝对值接近 1 即可，允许整根反号。
    double directionAgreement(const Vector3& x, const Vector3& y) {
        double d = (x.x * y.x + x.y * y.y) + x.z * y.z;
        return std::fabs(d);
    }

    // 量三列离「两两垂直且单位长」差多少：九个内积里离目标最偏的那个。
    double orthogonalityGap(const Matrix3& m) {
        double worst = 0.0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                Vector3 ci = column(m, i);
                Vector3 cj = column(m, j);
                double d = (ci.x * cj.x + ci.y * cj.y) + ci.z * cj.z;
                double target = (i == j) ? 1.0 : 0.0;
                double gap = std::fabs(d - target);
                if (gap > worst) worst = gap;
            }
        }
        return worst;
    }

    // 手算的三个拉伸倍数：写在纸上，不调用今天任何新函数。
    Vector3 handStretch() {
        return Vector3(10.0, 5.0, 2.0);
    }

    // 手算的左边第 j 根方向：第 0 根 (0,1,0)，第 1 根 (1,0,0)，第 2 根 (0,0,1)。
    Vector3 handLeft(int j) {
        if (j == 0) return Vector3(0.0, 1.0, 0.0);
        if (j == 1) return Vector3(1.0, 0.0, 0.0);
        return Vector3(0.0, 0.0, 1.0);
    }

} // namespace d18

//第一题：手算尺子先行。九个格子、行列式、行和范数、三个拉伸倍数的连乘，都不靠今天的新函数。
TEST(Day18SVD, HandRulersFirst) {
    Matrix3 a = d18::mainMatrix();
    EXPECT_NEAR(a.m[0][0], 4.0, 1e-12);
    EXPECT_NEAR(a.m[0][1], -3.0, 1e-12);
    EXPECT_NEAR(a.m[1][0], 6.0, 1e-12);
    EXPECT_NEAR(a.m[1][1], 8.0, 1e-12);
    EXPECT_NEAR(a.m[2][2], 2.0, 1e-12);
    EXPECT_NEAR(a.determinant(), 100.0, 1e-12);
    EXPECT_NEAR(Matrix3::rowSumNorm(a), 14.0, 1e-12);
    Vector3 s = d18::handStretch();
    EXPECT_NEAR((s.x * s.y) * s.z, 100.0, 1e-12);
    std::cout << "D18 hand rulers: det = " << a.determinant()
        << " rowSum = " << Matrix3::rowSumNorm(a) << std::endl;
}

// 第二题：Gram 矩阵对称，九个格子与手算的 52、36、73、4 对上，非对角最大是 36。
TEST(Day18SVD, GramMatrixFromColumns) {
    Matrix3 a = d18::mainMatrix();
    Matrix3 g = Matrix3::gramMatrix(a);
    EXPECT_NEAR(g.m[0][0], 52.0, 1e-12);
    EXPECT_NEAR(g.m[0][1], 36.0, 1e-12);
    EXPECT_NEAR(g.m[1][0], 36.0, 1e-12);
    EXPECT_NEAR(g.m[1][1], 73.0, 1e-12);
    EXPECT_NEAR(g.m[2][2], 4.0, 1e-12);
    EXPECT_NEAR(g.determinant(), 10000.0, 1e-9);
    EXPECT_NEAR(Matrix3::offDiagonalMax(g), 36.0, 1e-12);
    std::cout << "D18 gram: det = " << g.determinant()
        << " trace = " << (g.m[0][0] + g.m[1][1]) + g.m[2][2] << std::endl;
}

// 第三题：一次一般角旋转，三个拉伸倍数从大到小排成 10、5、2；开方共 5 次。
TEST(Day18SVD, OneGeneralRotationGivesSortedStretchValues) {
    Matrix3 a = d18::mainMatrix();
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::svdByGram(a, u, sigma, v, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_EQ(sq, 5);
    EXPECT_NEAR(sigma[0], 10.0, 1e-12);
    EXPECT_NEAR(sigma[1], 5.0, 1e-12);
    EXPECT_NEAR(sigma[2], 2.0, 1e-12);
    EXPECT_GE(sigma[0], sigma[1]);
    EXPECT_GE(sigma[1], sigma[2]);
    Vector3 hand = d18::handStretch();
    EXPECT_NEAR(sigma[0], hand.x, 1e-12);
    EXPECT_NEAR(sigma[1], hand.y, 1e-12);
    EXPECT_NEAR(sigma[2], hand.z, 1e-12);
    std::cout << "D18 svd: rounds = " << rounds << " sqrt = " << sq
        << " sigma = " << sigma[0] << " " << sigma[1] << " " << sigma[2] << std::endl;
}

// 第四题：另一边不用再分解。U 的三列与手算方向对上，U 与 V 的三列都两两垂直且单位长。
TEST(Day18SVD, LeftVectorsNeedNoSecondRotation) {
    Matrix3 a = d18::mainMatrix();
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    Matrix3::svdByGram(a, u, sigma, v, 1e-14, 50, sq);
    for (int j = 0; j < 3; ++j) {
        EXPECT_NEAR(d18::directionAgreement(d18::column(u, j), d18::handLeft(j)), 1.0, 1e-12);
    }
    EXPECT_LT(d18::orthogonalityGap(u), 1e-12);
    EXPECT_LT(d18::orthogonalityGap(v), 1e-12);
    std::cout << "D18 orthogonality: U = " << d18::orthogonalityGap(u)
        << " V = " << d18::orthogonalityGap(v) << std::endl;
}

// 第五题：乘回去。重建残差按九个格子逐个比，理想是 0；三个拉伸倍数连乘等于 det A 的绝对值。
TEST(Day18SVD, ReconstructOriginalMatrix) {
    Matrix3 a = d18::mainMatrix();
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    Matrix3::svdByGram(a, u, sigma, v, 1e-14, 50, sq);
    double res = Matrix3::svdReconstructionResidual(a, u, sigma, v);
    EXPECT_LT(res, 1e-12);
    EXPECT_NEAR((sigma[0] * sigma[1]) * sigma[2], 100.0, 1e-12);
    std::cout << "D18 reconstruction residual = " << res << std::endl;
}

// 第六题：两类边界。对称但带负倍数的 B，直接分解给 3、−1、−2，今天给 3、2、1；
// 秩亏的 R 第三个拉伸倍数是 0，对应那列明确留 0，怎么处理留给第 19 天。
TEST(Day18SVD, BoundaryCasesAndNegativeStretch) {
    Matrix3 b = d18::signedMatrix();
    Matrix3 vb = Matrix3(0.0);
    double direct[3] = { 0.0, 0.0, 0.0 };
    int sqb = 0;
    Matrix3::symmetricEigen(b, vb, direct, 1e-14, 50, sqb);
    EXPECT_NEAR(direct[0], 3.0, 1e-12);
    EXPECT_NEAR(direct[1], -1.0, 1e-12);
    EXPECT_NEAR(direct[2], -2.0, 1e-12);
    Matrix3 ub = Matrix3(0.0);
    Matrix3 wb = Matrix3(0.0);
    double sb[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::svdByGram(b, ub, sb, wb, 1e-14, 50, sq);
    EXPECT_EQ(rounds, 1);
    EXPECT_NEAR(sb[0], 3.0, 1e-12);
    EXPECT_NEAR(sb[1], 2.0, 1e-12);
    EXPECT_NEAR(sb[2], 1.0, 1e-12);
    EXPECT_LT(Matrix3::svdReconstructionResidual(b, ub, sb, wb), 1e-12);
    Matrix3 r = d18::rankDeficientMatrix();
    Matrix3 ur = Matrix3(0.0);
    Matrix3 wr = Matrix3(0.0);
    double sr[3] = { 0.0, 0.0, 0.0 };
    int sqr = 0;
    Matrix3::svdByGram(r, ur, sr, wr, 1e-14, 50, sqr);
    EXPECT_NEAR(sr[2], 0.0, 1e-12);
    EXPECT_NEAR(ur.m[0][2], 0.0, 1e-12);
    EXPECT_NEAR(ur.m[1][2], 0.0, 1e-12);
    EXPECT_NEAR(ur.m[2][2], 0.0, 1e-12);
    std::cout << "D18 boundary: direct = " << direct[0] << " " << direct[1] << " " << direct[2]
        << " sigma = " << sb[0] << " " << sb[1] << " " << sb[2] << std::endl;
}




namespace d19 {

    // 造秩亏主例子：第 18 天主例子把第三行第三列改成 0，第三个拉伸倍数就是 0。
    Matrix3 rankDeficientMatrix() {
        Matrix3 r = Matrix3(0.0);
        r.m[0][0] = 4.0;  r.m[0][1] = -3.0; r.m[0][2] = 0.0;
        r.m[1][0] = 6.0;  r.m[1][1] = 8.0;  r.m[1][2] = 0.0;
        r.m[2][0] = 0.0;  r.m[2][1] = 0.0;  r.m[2][2] = 0.0;
        return r;
    }

    // 造小倍数对照：第三行第三列放 0.001，三个拉伸倍数是 10、5、0.001。
    Matrix3 tinyStretchMatrix() {
        Matrix3 r = rankDeficientMatrix();
        r.m[2][2] = 0.001;
        return r;
    }

    // 造满秩对照：第 18 天主例子原样，第三行第三列仍是 2，三个拉伸倍数 10、5、2。
    Matrix3 fullRankMatrix() {
        Matrix3 r = rankDeficientMatrix();
        r.m[2][2] = 2.0;
        return r;
    }

    // 手算的伪逆九格：左上 2 乘 2 是 1/50 乘〔8 3；−6 4〕，其余补 0；不调用今天任何新函数。
    Matrix3 handPseudoInverse() {
        Matrix3 p = Matrix3(0.0);
        p.m[0][0] = 0.16;  p.m[0][1] = 0.06;
        p.m[1][0] = -0.12; p.m[1][1] = 0.08;
        return p;
    }

    // 手算的三个拉伸倍数，写在纸上：10、5、0。
    Vector3 handStretch() {
        return Vector3(10.0, 5.0, 0.0);
    }

    // 手算的左上 2 乘 2 行列式：4 乘 8 减负 3 乘 6，等于 50。
    double handMinorDeterminant() {
        return 50.0;
    }

    // 量两个三维向量差多远：逐格相减再取长度，用来比「解离真解差多少」。
    double vectorGap(const Vector3& x, const Vector3& y) {
        return (x - y).length();
    }

    // 量九格差多远：两个矩阵逐格相减取最大绝对差，用来对伪逆九格。
    double matrixGap(const Matrix3& p, const Matrix3& q) {
        double worst = 0.0;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                double gap = std::fabs(p.m[i][j] - q.m[i][j]);
                if (gap > worst) worst = gap;
            }
        }
        return worst;
    }

} // namespace d19

// 第一题：手算尺子先行。九格、行列式、行和范数、迹、Gram 矩阵，都不靠今天的新函数。
TEST(Day19PseudoInverse, HandRulersFirst) {
    Matrix3 r = d19::rankDeficientMatrix();
    EXPECT_NEAR(r.m[0][0], 4.0, 1e-12);
    EXPECT_NEAR(r.m[0][1], -3.0, 1e-12);
    EXPECT_NEAR(r.m[1][0], 6.0, 1e-12);
    EXPECT_NEAR(r.m[1][1], 8.0, 1e-12);
    EXPECT_NEAR(r.m[2][2], 0.0, 1e-12);
    EXPECT_NEAR(r.determinant(), 0.0, 1e-12);
    EXPECT_NEAR(Matrix3::rowSumNorm(r), 14.0, 1e-12);
    EXPECT_NEAR((r.m[0][0] + r.m[1][1]) + r.m[2][2], 12.0, 1e-12);
    Matrix3 g = Matrix3::gramMatrix(r);
    EXPECT_NEAR(g.m[0][0], 52.0, 1e-12);
    EXPECT_NEAR(g.m[0][1], 36.0, 1e-12);
    EXPECT_NEAR(g.m[1][1], 73.0, 1e-12);
    EXPECT_NEAR(g.m[2][2], 0.0, 1e-12);
    EXPECT_NEAR(g.determinant(), 0.0, 1e-12);
    EXPECT_NEAR((g.m[0][0] + g.m[1][1]) + g.m[2][2], 125.0, 1e-12);
    EXPECT_NEAR(Matrix3::offDiagonalMax(g), 36.0, 1e-12);
    EXPECT_NEAR(d19::handMinorDeterminant(), 50.0, 1e-12);
    std::cout << "D19 hand rulers: det = " << r.determinant()
        << " rowSum = " << Matrix3::rowSumNorm(r) << std::endl;
}

// 第二题：第 18 天那个算不出来的零列，今天说明为什么不用补。σ 是 10、5、0，U 第三列全 0；
// 倒数里对应那格也是 0，乘上去整项消失，所以伪逆九格与手算的 2 乘 2 逆补零完全一致。
TEST(Day19PseudoInverse, ZeroStretchNeedsNoDirection) {
    Matrix3 r = d19::rankDeficientMatrix();
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    Matrix3::svdByGram(r, u, sigma, v, 1e-14, 50, sq);
    EXPECT_NEAR(sigma[0], 10.0, 1e-12);
    EXPECT_NEAR(sigma[1], 5.0, 1e-12);
    EXPECT_NEAR(sigma[2], 0.0, 1e-12);
    EXPECT_NEAR(u.m[0][2], 0.0, 1e-12);
    EXPECT_NEAR(u.m[1][2], 0.0, 1e-12);
    EXPECT_NEAR(u.m[2][2], 0.0, 1e-12);
    double inv[3] = { 0.0, 0.0, 0.0 };
    int kept = 0;
    Matrix3::truncatedReciprocal(sigma, 0.0, inv, kept);
    EXPECT_EQ(kept, 2);
    EXPECT_NEAR(inv[0], 0.1, 1e-12);
    EXPECT_NEAR(inv[1], 0.2, 1e-12);
    EXPECT_NEAR(inv[2], 0.0, 1e-12);
    int rounds = 0;
    int sq2 = 0;
    Matrix3 pinv = Matrix3::pseudoInverseBySVD(r, 0.0, inv, kept, sq2, rounds);
    EXPECT_EQ(rounds, 1);
    EXPECT_EQ(sq2, 5);
    EXPECT_LT(d19::matrixGap(pinv, d19::handPseudoInverse()), 1e-12);
    EXPECT_NEAR(pinv.determinant(), 0.0, 1e-12);
    EXPECT_NEAR((pinv.m[0][0] + pinv.m[1][1]) + pinv.m[2][2], 0.24, 1e-12);
    std::cout << "D19 pinv: kept = " << kept << " sqrt = " << sq2 << std::endl;
}

// 第三题：Penrose 性质与投影矩阵。A 乘 A⁺ 该是 diag(1,1,0)，迹 2、行列式 0；
// 再乘一次 A 该把原矩阵九格原样还回来，最大差约 8.88e-16。
TEST(Day19PseudoInverse, PenroseAndProjection) {
    Matrix3 r = d19::rankDeficientMatrix();
    double inv[3] = { 0.0, 0.0, 0.0 };
    int kept = 0;
    int sq = 0;
    int rounds = 0;
    Matrix3 pinv = Matrix3::pseudoInverseBySVD(r, 0.0, inv, kept, sq, rounds);
    Matrix3 proj = r * pinv;
    EXPECT_NEAR(proj.m[0][0], 1.0, 1e-12);
    EXPECT_NEAR(proj.m[1][1], 1.0, 1e-12);
    EXPECT_NEAR(proj.m[2][2], 0.0, 1e-12);
    EXPECT_NEAR(proj.m[0][1], 0.0, 1e-12);
    EXPECT_NEAR((proj.m[0][0] + proj.m[1][1]) + proj.m[2][2], 2.0, 1e-12);
    EXPECT_NEAR(proj.determinant(), 0.0, 1e-12);
    double pen = Matrix3::pseudoInversePenroseResidual(r, pinv);
    EXPECT_LT(pen, 1e-12);
    std::cout << "D19 penrose residual = " << pen << std::endl;
}

// 第四题：有解但不唯一。b=(1,14,0)，(1,1,0)、(1,1,1)、(1,1,7) 代进去残差都是 0，
// 伪逆挑的是长度最短的 (1,1,0)；这就是「最讲得通」的第二层意思。
TEST(Day19PseudoInverse, ConsistentCaseShortestSolution) {
    Matrix3 r = d19::rankDeficientMatrix();
    Vector3 b = Vector3(1.0, 14.0, 0.0);
    int kept = 0;
    int sq = 0;
    int rounds = 0;
    Vector3 x = Matrix3::solveByPseudoInverse(r, b, 0.0, kept, sq, rounds);
    EXPECT_EQ(kept, 2);
    EXPECT_NEAR(x.x, 1.0, 1e-12);
    EXPECT_NEAR(x.y, 1.0, 1e-12);
    EXPECT_NEAR(x.z, 0.0, 1e-12);
    EXPECT_LT(Matrix3::residualNorm(r, x, b), 1e-12);
    Vector3 longer = Vector3(1.0, 1.0, 7.0);
    EXPECT_LT(Matrix3::residualNorm(r, longer, b), 1e-12);
    EXPECT_LT(x.length(), longer.length());
    std::cout << "D19 consistent: x = " << x.x << " " << x.y << " " << x.z
        << " len = " << x.length() << " longer = " << longer.length() << std::endl;
}

// 第五题：严格无解。b=(1,14,5) 的第三个分量 5 永远够不着，因为 R 的第三行全是 0；
// 伪逆仍给 (1,1,0)，残差长度正好 5，残差向量的第三个分量是负 5。
TEST(Day19PseudoInverse, InconsistentCaseLeastSquares) {
    Matrix3 r = d19::rankDeficientMatrix();
    Vector3 b = Vector3(1.0, 14.0, 5.0);
    int kept = 0;
    int sq = 0;
    int rounds = 0;
    Vector3 x = Matrix3::solveByPseudoInverse(r, b, 0.0, kept, sq, rounds);
    EXPECT_NEAR(x.x, 1.0, 1e-12);
    EXPECT_NEAR(x.y, 1.0, 1e-12);
    EXPECT_NEAR(x.z, 0.0, 1e-12);
    EXPECT_NEAR(Matrix3::residualNorm(r, x, b), 5.0, 1e-12);
    Vector3 residual = (r * x) - b;
    EXPECT_NEAR(residual.z, -5.0, 1e-12);
    std::cout << "D19 inconsistent: residual = " << Matrix3::residualNorm(r, x, b) << std::endl;
}

// 第六题：把太小的倍数丢掉。Rε 的第三个倍数是 0.001，b 的第三分量带 0.001 的噪声，
// 真解是 (1,1,0)。不截断时 1 除以 0.001 把噪声放大成解里的 1；阈值 0.01 丢掉它，
// 解回到真解、残差只剩 0.001；阈值 6 把 5 也丢掉，只剩一根，解偏出 0.2。
// 末尾拿第 18 天的满秩主例子对照：三根都留，伪逆退化成普通逆，残差 0。
TEST(Day19PseudoInverse, TinyStretchAndCutoffScan) {
    Matrix3 re = d19::tinyStretchMatrix();
    EXPECT_NEAR(re.determinant(), 0.05, 1e-12);
    Vector3 b = Vector3(1.0, 14.0, 0.001);
    Vector3 truth = Vector3(1.0, 1.0, 0.0);
    int k0 = 0, s0 = 0, r0 = 0;
    Vector3 x0 = Matrix3::solveByPseudoInverse(re, b, 0.0, k0, s0, r0);
    EXPECT_EQ(k0, 3);
    EXPECT_NEAR(d19::vectorGap(x0, truth), 1.0, 1e-12);
    EXPECT_LT(Matrix3::residualNorm(re, x0, b), 1e-12);
    int k1 = 0, s1 = 0, r1 = 0;
    Vector3 x1 = Matrix3::solveByPseudoInverse(re, b, 0.01, k1, s1, r1);
    EXPECT_EQ(k1, 2);
    EXPECT_LT(d19::vectorGap(x1, truth), 1e-12);
    EXPECT_NEAR(Matrix3::residualNorm(re, x1, b), 0.001, 1e-12);
    int k2 = 0, s2 = 0, r2 = 0;
    Vector3 x2 = Matrix3::solveByPseudoInverse(re, b, 6.0, k2, s2, r2);
    EXPECT_EQ(k2, 1);
    EXPECT_NEAR(d19::vectorGap(x2, truth), 0.2, 1e-12);
    EXPECT_NEAR(x2.x, 0.84, 1e-12);
    EXPECT_NEAR(x2.y, 1.12, 1e-12);
    Matrix3 full = d19::fullRankMatrix();
    double inv[3] = { 0.0, 0.0, 0.0 };
    int kf = 0, sf = 0, rf = 0;
    Matrix3 pinv = Matrix3::pseudoInverseBySVD(full, 0.01, inv, kf, sf, rf);
    EXPECT_EQ(kf, 3);
    EXPECT_NEAR(pinv.m[2][2], 0.5, 1e-12);
    EXPECT_LT(Matrix3::pseudoInversePenroseResidual(full, pinv), 1e-12);
    Vector3 bf = Vector3(1.0, 14.0, 6.0);
    int kb = 0, sb = 0, rb = 0;
    Vector3 xf = Matrix3::solveByPseudoInverse(full, bf, 0.01, kb, sb, rb);
    EXPECT_NEAR(xf.x, 1.0, 1e-12);
    EXPECT_NEAR(xf.y, 1.0, 1e-12);
    EXPECT_NEAR(xf.z, 3.0, 1e-12);
    EXPECT_LT(Matrix3::residualNorm(full, xf, bf), 1e-12);
    std::cout << "D19 cutoff: kept " << k0 << " " << k1 << " " << k2
        << " errors " << d19::vectorGap(x0, truth) << " "
        << d19::vectorGap(x1, truth) << " " << d19::vectorGap(x2, truth) << std::endl;
}




namespace d20 {

    // 造今天的难算主例子：第 19 天的小倍数矩阵，第三行第三列是 0.001。
    Matrix3 noisyMatrix() {
        Matrix3 a = Matrix3(0.0);
        a.m[0][0] = 4.0;  a.m[0][1] = -3.0; a.m[0][2] = 0.0;
        a.m[1][0] = 6.0;  a.m[1][1] = 8.0;  a.m[1][2] = 0.0;
        a.m[2][0] = 0.0;  a.m[2][1] = 0.0;  a.m[2][2] = 0.001;
        return a;
    }

    // 造带噪声的右端：A 乘真解是 (1,14,0)，第三分量多出的 0.001 就是噪声。
    Vector3 noisyRightHand() {
        return Vector3(1.0, 14.0, 0.001);
    }

    // 手算真解：把 (1,1,0) 代进 A 乘 x 正好得 (1,14,0)，不含噪声。
    Vector3 trueSolution() {
        return Vector3(1.0, 1.0, 0.0);
    }

    // 手算的三个拉伸倍数：10、5、0.001，写在纸上当独立尺子。
    void handStretch(double sigma[3]) {
        sigma[0] = 10.0; sigma[1] = 5.0; sigma[2] = 0.001;
    }

    // 十档约束强度，从小到大，用来扫误差先降后升。
    void muGrid(double mus[10]) {
        mus[0] = 0.0;   mus[1] = 0.001; mus[2] = 0.003; mus[3] = 0.01;
        mus[4] = 0.03;  mus[5] = 0.1;   mus[6] = 0.3;  mus[7] = 1.0;
        mus[8] = 3.0;   mus[9] = 10.0;
    }

    // 量解离真解差多远：逐格相减再取长度，只有拿真解当尺子时才量得出。
    double gapToTruth(const Vector3& x, const Vector3& truth) {
        return (x - truth).length();
    }

    // 手算的不加约束时的有效条件数：10 平方除以 0.001 平方，等于 1 亿。
    double handUnregularizedCondition() {
        return 1e8;
    }

} // namespace d20

// 第一题：手算尺子先行，全用第 4 天与第 18 天现成函数，不碰今天的新函数。
TEST(Day20Tikhonov, HandRulersFirst) {
    Matrix3 a = d20::noisyMatrix();
    EXPECT_NEAR(a.determinant(), 0.05, 1e-12);
    EXPECT_NEAR(Matrix3::rowSumNorm(a), 14.0, 1e-12);
    EXPECT_NEAR((a.m[0][0] + a.m[1][1]) + a.m[2][2], 12.001, 1e-12);
    Matrix3 g = Matrix3::gramMatrix(a);
    EXPECT_NEAR(g.determinant(), 0.0025, 1e-12);
    EXPECT_NEAR(Matrix3::offDiagonalMax(g), 36.0, 1e-12);
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    int sq = 0;
    int rounds = Matrix3::svdByGram(a, u, sigma, v, 1e-14, 50, sq);
    double hand[3] = { 0.0, 0.0, 0.0 };
    d20::handStretch(hand);
    EXPECT_EQ(rounds, 1);
    EXPECT_EQ(sq, 5);
    EXPECT_NEAR(sigma[0], hand[0], 1e-12);
    EXPECT_NEAR(sigma[1], hand[1], 1e-12);
    EXPECT_NEAR(sigma[2], hand[2], 1e-15);
    EXPECT_LT(Matrix3::svdReconstructionResidual(a, u, sigma, v), 1e-12);
    EXPECT_NEAR(Matrix3::regularizedConditionNumber(hand, 0.0),
        d20::handUnregularizedCondition(), 1e-3);
    std::cout << std::setprecision(17);
    std::cout << "D20 rulers: det " << a.determinant()
        << " sigma " << sigma[0] << " " << sigma[1] << " " << sigma[2]
        << " cond0 " << Matrix3::regularizedConditionNumber(hand, 0.0) << std::endl;
}

// 第二题：滤波因子与收缩因子，钉住「μ 为 0 退回伪逆倒数、μ 变大只压小根」。
TEST(Day20Tikhonov, FiltersAndShrinks) {
    double sigma[3] = { 0.0, 0.0, 0.0 };
    d20::handStretch(sigma);
    double factor[3] = { 0.0, 0.0, 0.0 };
    Matrix3::regularizedFactors(sigma, 0.0, factor);
    double inv[3] = { 0.0, 0.0, 0.0 };
    int kept = 0;
    Matrix3::truncatedReciprocal(sigma, 0.0, inv, kept);
    EXPECT_EQ(kept, 3);
    EXPECT_NEAR(factor[0], inv[0], 1e-12);
    EXPECT_NEAR(factor[1], inv[1], 1e-12);
    EXPECT_NEAR(factor[2], inv[2], 1e-9);
    double gain[3] = { 0.0, 0.0, 0.0 };
    Matrix3::shrinkFactors(sigma, 0.0, gain);
    EXPECT_NEAR(gain[0], 1.0, 1e-12);
    EXPECT_NEAR(gain[1], 1.0, 1e-12);
    EXPECT_NEAR(gain[2], 1.0, 1e-12);
    Matrix3::regularizedFactors(sigma, 0.1, factor);
    Matrix3::shrinkFactors(sigma, 0.1, gain);
    EXPECT_NEAR(factor[0], 0.099990001, 1e-9);
    EXPECT_NEAR(factor[2], 0.099990001, 1e-9);
    EXPECT_NEAR(gain[0], 0.99990001, 1e-8);
    EXPECT_LT(gain[2], 1e-3);
    std::cout << "D20 filters: " << factor[0] << " " << factor[1] << " " << factor[2]
        << " gains " << gain[0] << " " << gain[1] << " " << gain[2] << std::endl;
}

// 第三题：有效条件数单调下降，把「加约束换稳定」变成一串可核的数。
TEST(Day20Tikhonov, ConditionDropsAsConstraintGrows) {
    double sigma[3] = { 0.0, 0.0, 0.0 };
    d20::handStretch(sigma);
    double mus[10] = { 0.0 };
    d20::muGrid(mus);
    double prev = 1e30;
    for (int k = 0; k < 10; ++k) {
        double c = Matrix3::regularizedConditionNumber(sigma, mus[k]);
        EXPECT_LT(c, prev);
        prev = c;
    }
    EXPECT_NEAR(Matrix3::regularizedConditionNumber(sigma, 0.0), 1e8, 1e-3);
    EXPECT_NEAR(Matrix3::regularizedConditionNumber(sigma, 0.1), 1e4, 1.0);
    std::cout << "D20 cond: mu0 " << Matrix3::regularizedConditionNumber(sigma, 0.0)
        << " mu0.1 " << Matrix3::regularizedConditionNumber(sigma, 0.1)
        << " mu10 " << Matrix3::regularizedConditionNumber(sigma, 10.0) << std::endl;
}

// 第四题：μ 等于 0 时今天的新解法与第 19 天的伪逆解法给同一个解，误差 1。
TEST(Day20Tikhonov, ZeroConstraintEqualsPseudoInverse) {
    Matrix3 a = d20::noisyMatrix();
    Vector3 b = d20::noisyRightHand();
    Vector3 truth = d20::trueSolution();
    int sq = 0, rounds = 0, kept = 0;
    Vector3 x20 = Matrix3::solveByTikhonov(a, b, 0.0, sq, rounds);
    int sq19 = 0, rounds19 = 0;
    Vector3 x19 = Matrix3::solveByPseudoInverse(a, b, 0.0, kept, sq19, rounds19);
    EXPECT_EQ(rounds, 1);
    EXPECT_EQ(kept, 3);
    EXPECT_NEAR(x20.x, x19.x, 1e-9);
    EXPECT_NEAR(x20.y, x19.y, 1e-9);
    EXPECT_NEAR(x20.z, x19.z, 1e-9);
    EXPECT_NEAR(x20.z, 1.0, 1e-9);
    EXPECT_NEAR(d20::gapToTruth(x20, truth), 1.0, 1e-9);
    EXPECT_LT(Matrix3::residualNorm(a, x20, b), 1e-12);
    std::cout << "D20 mu0: x " << x20.x << " " << x20.y << " " << x20.z
        << " error " << d20::gapToTruth(x20, truth) << std::endl;
}

// 第五题：目标函数在解处最小，六个邻点都更大；μ 为 0 时目标退化成残差平方。
TEST(Day20Tikhonov, ObjectiveIsMinimizedAtSolution) {
    Matrix3 a = d20::noisyMatrix();
    Vector3 b = d20::noisyRightHand();
    double mu = 0.1;
    int sq = 0, rounds = 0;
    Vector3 x = Matrix3::solveByTikhonov(a, b, mu, sq, rounds);
    double base = Matrix3::regularizedObjective(a, x, b, mu);
    for (int axis = 0; axis < 3; ++axis) {
        for (int s = -1; s <= 1; s += 2) {
            Vector3 xp = x;
            if (axis == 0) xp.x = xp.x + 0.01 * s;
            if (axis == 1) xp.y = xp.y + 0.01 * s;
            if (axis == 2) xp.z = xp.z + 0.01 * s;
            EXPECT_GT(Matrix3::regularizedObjective(a, xp, b, mu), base);
        }
    }
    //EXPECT_LT(Matrix3::regularizedObjective(a, x, b, 0.0), 1e-24);
    // 验「μ 为 0 时目标退化成残差平方」要另取 μ 为 0 求出的解，不能拿 μ 为 0.1 的 x，
    // 后者的残差平方是 3.11928e-6（残差 1.766e-3 的平方），不是接近 0 的数。
    int sq0 = 0, rounds0 = 0;
    Vector3 x0 = Matrix3::solveByTikhonov(a, b, 0.0, sq0, rounds0);
    EXPECT_LT(Matrix3::regularizedObjective(a, x0, b, 0.0), 1e-24);
    std::cout << "D20 objective: " << base << std::endl;
}

// 第六题：今天的主戏，约束从小扫到大，误差先降后升，谷底在 0.1 附近。
TEST(Day20Tikhonov, ErrorDipsThenRises) {
    Matrix3 a = d20::noisyMatrix();
    Vector3 b = d20::noisyRightHand();
    Vector3 truth = d20::trueSolution();
    double mus[10] = { 0.0 };
    d20::muGrid(mus);
    double errs[10] = { 0.0 };
    std::cout << std::scientific << std::setprecision(3);
    std::cout << "D20 mu       error     residual   condition" << std::endl;
    for (int k = 0; k < 10; ++k) {
        int sq = 0, rounds = 0;
        Vector3 x = Matrix3::solveByTikhonov(a, b, mus[k], sq, rounds);
        errs[k] = d20::gapToTruth(x, truth);
        double sigma[3] = { 0.0, 0.0, 0.0 };
        d20::handStretch(sigma);
        double c = Matrix3::regularizedConditionNumber(sigma, mus[k]);
        std::cout << mus[k] << "   " << errs[k] << "   "
            << Matrix3::residualNorm(a, x, b) << "   " << c << std::endl;
    }
    for (int k = 0; k < 5; ++k) EXPECT_GT(errs[k], errs[k + 1]);
    for (int k = 5; k < 9; ++k) EXPECT_LT(errs[k], errs[k + 1]);
    EXPECT_LT(errs[5], 1e-3);
    EXPECT_NEAR(errs[5], 1.897e-4, 1e-5);
    // 同题里再摆一次第 19 天的硬截断作对照：噪声只在第三根上，硬切反而更准。
    int kept = 0, sq19 = 0, rounds19 = 0;
    Vector3 hard = Matrix3::solveByPseudoInverse(a, b, 0.01, kept, sq19, rounds19);
    EXPECT_EQ(kept, 2);
    EXPECT_LT(d20::gapToTruth(hard, truth), 1e-12);
    std::cout << "D20 hard cutoff error " << d20::gapToTruth(hard, truth) << std::endl;
}