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
#include "../include/GeoBase/BezierCurve.h"


namespace d22 {

    // 八档段数：从 1 开始每次翻倍，最后一档是 128。
    const int SEGMENTS[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

    // 主例子的三个控制点：二次贝塞尔，形状是 xy 平面上的一段抛物线。
    BezierCurve parabola() {
        std::vector<Point3> p;
        p.push_back(Point3(0.0, 0.0, 0.0));
        p.push_back(Point3(0.5, 0.0, 0.0));
        p.push_back(Point3(1.0, 0.5, 0.0));
        return BezierCurve(p);
    }

    // 匀速直线对照：同样三个控制点但共线等距，速度恒为 1，弧长精确 1。
    BezierCurve straightLine() {
        std::vector<Point3> p;
        p.push_back(Point3(0.0, 0.0, 0.0));
        p.push_back(Point3(0.5, 0.0, 0.0));
        p.push_back(Point3(1.0, 0.0, 0.0));
        return BezierCurve(p);
    }

    // 手算的精确弧长：二分之一乘根号 2 加 ln(1 加根号 2)。
    double exactLength() {
        double s = std::sqrt(2.0);
        return 0.5 * (s + std::log(1.0 + s));
    }

    // 手算速度：根号下 1 加 t 的平方，当独立尺子核对程序算出的导数长度。
    double handSpeed(double t) {
        return std::sqrt(1.0 + t * t);
    }

    // 量误差：估出来的弧长减精确弧长，再取绝对值。
    double gap(double value) {
        return std::fabs(value - exactLength());
    }

} // namespace d22


// 第一题：手算尺子先行。只用现成的 evaluate、derivative 与今天的速度函数，不调用三种积分。
TEST(Day22ArcLength, HandRulersFirst) {
    BezierCurve c = d22::parabola();
    Point3 atHalf = c.evaluate(0.5);
    Vector3 dHalf = c.derivative(0.5);
    EXPECT_NEAR(atHalf.x, 0.5, 1e-14);
    EXPECT_NEAR(atHalf.y, 0.125, 1e-14);
    EXPECT_NEAR(atHalf.z, 0.0, 1e-14);
    EXPECT_NEAR(dHalf.x, 1.0, 1e-14);
    EXPECT_NEAR(dHalf.y, 0.5, 1e-14);
    EXPECT_NEAR(dHalf.z, 0.0, 1e-14);
    int sq = 0;
    EXPECT_NEAR(BezierCurve::speedAt(c, 0.5, sq), d22::handSpeed(0.5), 1e-14);
    EXPECT_EQ(sq, 1);
    EXPECT_NEAR(d22::exactLength(), 1.147793574696319, 1e-14);
    std::cout << "D22 exact length " << d22::exactLength() << std::endl;
}

// 第二题：n 等于 4 时三种办法的数值、高低方向与开方次数，全部对着手算尺子核。
TEST(Day22ArcLength, ThreeMethodsAtFourSegments) {
    BezierCurve c = d22::parabola();
    int sl = 0, st = 0, ss = 0;
    double left = BezierCurve::arcLengthLeft(c, 4, sl);
    double trap = BezierCurve::arcLengthTrapezoid(c, 4, st);
    double simp = BezierCurve::arcLengthSimpson(c, 4, ss);
    EXPECT_NEAR(left, 1.0997025987885776, 1e-12);
    EXPECT_NEAR(trap, 1.1514792940852145, 1e-12);
    EXPECT_NEAR(simp, 1.1477928571618907, 1e-12);
    EXPECT_LT(left, d22::exactLength());
    EXPECT_GT(trap, d22::exactLength());
    EXPECT_EQ(sl, 4);
    EXPECT_EQ(st, 5);
    EXPECT_EQ(ss, 9);
    std::cout << "D22 n=4 left " << left << " trap " << trap << " simpson " << simp << std::endl;
}

// 第三题：段数翻倍误差降几倍。八档扫完，后三档比值分别贴 2、4、16。
TEST(Day22ArcLength, DoublingSegmentsErrorRatios) {
    BezierCurve c = d22::parabola();
    double el[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
    double et[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
    double es[8] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };
    int sq = 0;
    for (int k = 0; k < 8; ++k) {
        int n = d22::SEGMENTS[k];
        el[k] = d22::gap(BezierCurve::arcLengthLeft(c, n, sq));
        et[k] = d22::gap(BezierCurve::arcLengthTrapezoid(c, n, sq));
        es[k] = d22::gap(BezierCurve::arcLengthSimpson(c, n, sq));
    }
    for (int k = 0; k < 7; ++k) {
        EXPECT_GT(el[k], el[k + 1]);
        EXPECT_GT(et[k], et[k + 1]);
        EXPECT_GT(es[k], es[k + 1]);
    }
    EXPECT_NEAR(BezierCurve::errorRatio(el[5], el[6]), 1.9911, 0.01);
    EXPECT_NEAR(BezierCurve::errorRatio(et[5], et[6]), 4.0000, 0.01);
    EXPECT_NEAR(BezierCurve::errorRatio(es[5], es[6]), 15.9995, 0.1);
    EXPECT_NEAR(BezierCurve::errorRatio(1.0, 0.0), 0.0, 1e-14);
    std::cout << "D22 ratio n=32->64 left " << BezierCurve::errorRatio(el[5], el[6])
        << " trap " << BezierCurve::errorRatio(et[5], et[6])
        << " simpson " << BezierCurve::errorRatio(es[5], es[6]) << std::endl;
}

// 第四题：达到 1e-6 各要多少段、多少次开方；左矩形 2000 段内都达不到。
TEST(Day22ArcLength, CostToReachOneMicro) {
    BezierCurve c = d22::parabola();
    int s243 = 0, s242 = 0, s4 = 0, s3 = 0, s2000 = 0;
    EXPECT_LT(d22::gap(BezierCurve::arcLengthTrapezoid(c, 243, s243)), 1e-6);
    EXPECT_GE(d22::gap(BezierCurve::arcLengthTrapezoid(c, 242, s242)), 1e-6);
    EXPECT_EQ(s243, 244);
    EXPECT_LT(d22::gap(BezierCurve::arcLengthSimpson(c, 4, s4)), 1e-6);
    EXPECT_GE(d22::gap(BezierCurve::arcLengthSimpson(c, 3, s3)), 1e-6);
    EXPECT_EQ(s4, 9);
    EXPECT_GE(d22::gap(BezierCurve::arcLengthLeft(c, 2000, s2000)), 1e-6);
    std::cout << "D22 cost 1e-6: trap 243 seg " << s243
        << " sqrt, simpson 4 seg " << s4 << " sqrt" << std::endl;
}

// 第五题：两类边界。匀速直线三种办法都该精确；Simpson 继续细分会撞机器精度地板。
TEST(Day22ArcLength, StraightLineAndMachineFloor) {
    BezierCurve line = d22::straightLine();
    int sq = 0;
    EXPECT_NEAR(BezierCurve::arcLengthLeft(line, 4, sq), 1.0, 1e-14);
    EXPECT_NEAR(BezierCurve::arcLengthTrapezoid(line, 4, sq), 1.0, 1e-14);
    EXPECT_NEAR(BezierCurve::arcLengthSimpson(line, 4, sq), 1.0, 1e-14);
    BezierCurve c = d22::parabola();
    EXPECT_LT(d22::gap(BezierCurve::arcLengthSimpson(c, 512, sq)), 1e-14);
    EXPECT_NEAR(BezierCurve::arcLengthSimpson(c, 1024, sq), d22::exactLength(), 1e-15);
    EXPECT_LT(d22::gap(BezierCurve::arcLengthSimpson(c, 2048, sq)), 1e-15);
    int bad = 0;
    EXPECT_DOUBLE_EQ(BezierCurve::arcLengthLeft(c, 0, bad), 0.0);
    EXPECT_DOUBLE_EQ(BezierCurve::arcLengthTrapezoid(c, -1, bad), 0.0);
    EXPECT_DOUBLE_EQ(BezierCurve::arcLengthSimpson(c, 0, bad), 0.0);
    EXPECT_EQ(bad, 0);
    std::cout << "D22 floor n=2048 " << d22::gap(BezierCurve::arcLengthSimpson(c, 2048, sq)) << std::endl;
}

// 第六题：今天要交的成果，一条命令把「段数翻倍误差降多少倍」整张表打出来。
TEST(Day22ArcLength, PrintTheDoublingTable) {
    BezierCurve c = d22::parabola();
    std::cout << "D22 n left_err left_ratio trap_err trap_ratio simpson_err simpson_ratio" << std::endl;
    double prev[3] = { 0.0, 0.0, 0.0 };
    for (int k = 0; k < 8; ++k) {
        int n = d22::SEGMENTS[k];
        int sq = 0;
        double e[3];
        e[0] = d22::gap(BezierCurve::arcLengthLeft(c, n, sq));
        e[1] = d22::gap(BezierCurve::arcLengthTrapezoid(c, n, sq));
        e[2] = d22::gap(BezierCurve::arcLengthSimpson(c, n, sq));
        double r[3] = { 0.0, 0.0, 0.0 };
        if (k > 0) {
            for (int j = 0; j < 3; ++j) r[j] = BezierCurve::errorRatio(prev[j], e[j]);
        }
        std::cout << n << " " << e[0] << " " << r[0] << " "
            << e[1] << " " << r[1] << " " << e[2] << " " << r[2] << std::endl;
        for (int j = 0; j < 3; ++j) prev[j] = e[j];
    }
    EXPECT_NEAR(d22::exactLength(), 1.147793574696319, 1e-14);
}