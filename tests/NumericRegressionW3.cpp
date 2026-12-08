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