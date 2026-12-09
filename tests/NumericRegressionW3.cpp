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