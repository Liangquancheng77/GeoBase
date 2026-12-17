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




namespace d23 {

    // 主例子：直接复用 d22 命名空间那条抛物线，不另造一条。
    BezierCurve parabola() {
        return d22::parabola();
    }

    // 匀速直线对照：复用 d22 的三个共线等距控制点。
    BezierCurve straightLine() {
        return d22::straightLine();
    }

    // 手算弧长函数：速度从 0 到 t 的积分，等于二分之一乘 t 乘根号下 1 加 t 平方，再加反双曲正弦 t。
    double exactS(double t) {
        return 0.5 * (t * std::sqrt(1.0 + t * t) + std::asinh(t));
    }

    // 手算曲率：1 除以 1 加 t 平方的 1.5 次方。
    double exactCurvature(double t) {
        return 1.0 / std::pow(1.0 + t * t, 1.5);
    }

    // 量弧长误差：估出来的值减精确弧长，再取绝对值。
    double gap(double value) {
        return std::fabs(value - d22::exactLength());
    }

    // 量反查误差：算出来的参数减真参数 0.5，再取绝对值。
    double paramGap(double t) {
        return std::fabs(t - 0.5);
    }

} // namespace d23

// 第一题：手算尺子先行。验闭式弧长函数、闭式曲率、速度，以及正向积分与第 22 天完全一致。
TEST(Day23InverseArcLength, HandRulersFirst) {
    BezierCurve c = d23::parabola();
    EXPECT_NEAR(d23::exactS(0.0), 0.0, 1e-14);
    EXPECT_NEAR(d23::exactS(0.5), 0.5201144097172754, 1e-14);
    EXPECT_NEAR(d23::exactS(1.0), d22::exactLength(), 1e-14);
    EXPECT_NEAR(d23::exactCurvature(0.0), 1.0, 1e-14);
    EXPECT_NEAR(d23::exactCurvature(1.0), 0.3535533905932737, 1e-14);
    int sq = 0;
    EXPECT_NEAR(BezierCurve::speedAt(c, 0.5, sq), d22::handSpeed(0.5), 1e-14);
    EXPECT_EQ(sq, 1);
    int sq2 = 0;
    EXPECT_NEAR(BezierCurve::curvatureAt(c, 0.5, sq2), d23::exactCurvature(0.5), 1e-14);
    EXPECT_EQ(sq2, 2);
    for (int n = 1; n <= 64; n = n * 2) {
        int a = 0, b = 0;
        EXPECT_DOUBLE_EQ(BezierCurve::arcLengthTo(c, 1.0, n, a),
            BezierCurve::arcLengthSimpson(c, n, b));
        EXPECT_EQ(a, 2 * n + 1);
    }
    EXPECT_DOUBLE_EQ(BezierCurve::arcLengthTo(c, 0.0, 8, sq), 0.0);
    std::cout << "D23 exact s(0.5) " << d23::exactS(0.5) << std::endl;
}

// 第二题：容差 1e-8 的自适应细分，验数值、细分次数、开方次数与最深四层。
TEST(Day23InverseArcLength, AdaptiveSplitsWhereCurvatureIsHigh) {
    BezierCurve c = d23::parabola();
    int splits = 0, sq = 0, deepest = 0;
    double val = BezierCurve::adaptiveArcLength(c, 0.0, 1.0, 1e-8, 16, 0, splits, sq, deepest);
    EXPECT_NEAR(val, 1.1477935746795507, 1e-14);
    EXPECT_LT(d23::gap(val), 1e-8);
    EXPECT_EQ(splits, 9);
    EXPECT_EQ(deepest, 4);
    EXPECT_EQ(sq, 171);
    EXPECT_EQ(sq / 9, 19);
    EXPECT_EQ(splits + 1, 10);
    int k0 = 0, k1 = 0;
    EXPECT_NEAR(BezierCurve::curvatureAt(c, 0.0, k0), 1.0, 1e-14);
    EXPECT_NEAR(BezierCurve::curvatureAt(c, 1.0, k1), 0.3535533905932737, 1e-14);
    double ka = BezierCurve::curvatureAt(c, 0.0, k0);
    double kb = BezierCurve::curvatureAt(c, 1.0, k1);
    EXPECT_GT(ka, kb);
    // 按区间长度分摊容差：前四分之一要切 3 次，末四分之一只切 1 次。
    int sa = 0, qa = 0, da = 0;
    BezierCurve::adaptiveArcLength(c, 0.0, 0.25, 2.5e-9, 16, 0, sa, qa, da);
    int sb = 0, qb = 0, db = 0;
    BezierCurve::adaptiveArcLength(c, 0.75, 1.0, 2.5e-9, 16, 0, sb, qb, db);
    EXPECT_EQ(sa, 3);
    EXPECT_EQ(sb, 1);
    std::cout << "D23 adaptive " << val << " gap " << d23::gap(val)
        << " splits " << splits << " sqrt " << sq << std::endl;
}

// 第三题：三档容差扫描，同等误差下把自适应与均匀的次数如实摆出来。
TEST(Day23InverseArcLength, ToleranceScanAndHonestCost) {
    BezierCurve c = d23::parabola();
    const double tols[3] = { 1e-6, 1e-8, 1e-10 };
    const int wantSqrt[3] = { 63, 171, 531 };
    const int wantLeaves[3] = { 4, 10, 30 };
    const int uniformN[3] = { 38, 58, 224 };
    for (int k = 0; k < 3; ++k) {
        int splits = 0, sq = 0, deepest = 0;
        double val = BezierCurve::adaptiveArcLength(c, 0.0, 1.0, tols[k], 16, 0, splits, sq, deepest);
        EXPECT_EQ(sq, wantSqrt[k]);
        EXPECT_EQ(splits + 1, wantLeaves[k]);
        double g = d23::gap(val);
        int found = 0;
        for (int n = 1; n <= 2000; ++n) {
            int s = 0;
            if (d23::gap(BezierCurve::arcLengthSimpson(c, n, s)) <= g) {
                found = n;
                break;
            }
        }
        EXPECT_EQ(found, uniformN[k]);
        std::cout << "D23 scan " << tols[k] << " gap " << g
            << " adaptive sqrt " << sq << " uniform sqrt " << (2 * found + 1) << std::endl;
    }
    // 如实写：只有第一档自适应比均匀省，另外两档反而更贵。
    EXPECT_LT(wantSqrt[0], 2 * uniformN[0] + 1);
    EXPECT_GT(wantSqrt[1], 2 * uniformN[1] + 1);
    EXPECT_GT(wantSqrt[2], 2 * uniformN[2] + 1);
    BezierCurve line = d23::straightLine();
    int ls = 0, lq = 0, ld = 0;
    EXPECT_NEAR(BezierCurve::adaptiveArcLength(line, 0.0, 1.0, 1e-8, 16, 0, ls, lq, ld), 1.0, 1e-14);
    EXPECT_EQ(ls, 0);
    EXPECT_EQ(lq, 9);
    EXPECT_EQ(ld, 0);
}

// 第四题：给定弧长 0.5201144097172754 反查参数，二分 39 轮对牛顿 4 轮。
TEST(Day23InverseArcLength, BisectVersusNewton) {
    BezierCurve c = d23::parabola();
    double target = d23::exactS(0.5);
    int rb = 0, sb = 0;
    double tb = BezierCurve::parameterByBisect(c, target, 32, 1e-12, 100, rb, sb);
    int rn = 0, sn = 0;
    double tn = BezierCurve::parameterByNewton(c, target, 32, 1e-12, 100, rn, sn);
    EXPECT_EQ(rb, 39);
    EXPECT_EQ(sb, 2535);
    EXPECT_EQ(rn, 4);
    EXPECT_EQ(sn, 329);
    EXPECT_LT(d23::paramGap(tb), 1e-9);
    EXPECT_LT(d23::paramGap(tn), 1e-9);
    EXPECT_EQ(sb, rb * 65);
    EXPECT_EQ(sn, 65 + rn * 66);
    // 复算脚本另给牛顿每轮残差 5.1909e-2、4.7449e-4、4.0279e-8、2.2204e-16，二次收敛；
    // 这里只验最终参数与轮数，不重复实现一遍迭代过程。
    EXPECT_LT(d23::paramGap(tn), d23::paramGap(tb));
    std::cout << "D23 inverse bisect " << tb << " rounds " << rb << " sqrt " << sb
        << " | newton " << tn << " rounds " << rn << " sqrt " << sn << std::endl;
}

// 第五题：反查精度被正向积分精度卡住，以及两个边界。
TEST(Day23InverseArcLength, InverseAccuracyCeiling) {
    BezierCurve c = d23::parabola();
    double target = d23::exactS(0.5);
    int sq = 0;
    double s32 = BezierCurve::arcLengthTo(c, 0.5, 32, sq);
    EXPECT_EQ(sq, 65);
    EXPECT_NEAR(std::fabs(s32 - target), 1.7771450977477343e-11, 1e-16);
    int sq64 = 0;
    double s64 = BezierCurve::arcLengthTo(c, 0.5, 64, sq64);
    EXPECT_EQ(sq64, 129);
    EXPECT_NEAR(std::fabs(s64 - target), 1.1106671138350066e-12, 1e-16);
    EXPECT_LT(std::fabs(s64 - target), std::fabs(s32 - target) / 10.0);
    // 目标为 0 时两条路都不迭代，直接给 0。
    int rb = 0, sqb = 0;
    EXPECT_DOUBLE_EQ(BezierCurve::parameterByBisect(c, 0.0, 32, 1e-12, 40, rb, sqb), 0.0);
    EXPECT_EQ(rb, 0);
    // 目标超过整条弧长：二分跑满轮数，一路把右端拉近 1。
    int ro = 0, sqo = 0;
    double to = BezierCurve::parameterByBisect(c, 9.0, 32, 1e-12, 40, ro, sqo);
    EXPECT_EQ(ro, 40);
    EXPECT_NEAR(to, 0.9999999999990905, 1e-12);
    std::cout << "D23 ceiling " << std::fabs(s32 - target)
        << " n64 " << std::fabs(s64 - target) << std::endl;
}

// 第六题：成果表。给四个弧长目标，一条命令把反查出的参数、轮数、开方次数全打出来。
TEST(Day23InverseArcLength, PrintTheInverseTable) {
    BezierCurve c = d23::parabola();
    const double frac[4] = { 0.25, 0.5, 0.75, 0.9 };
    for (int k = 0; k < 4; ++k) {
        double target = frac[k] * d22::exactLength();
        int rb = 0, sb = 0;
        double tb = BezierCurve::parameterByBisect(c, target, 32, 1e-12, 60, rb, sb);
        int rn = 0, sn = 0;
        double tn = BezierCurve::parameterByNewton(c, target, 32, 1e-12, 60, rn, sn);
        EXPECT_NEAR(tb, tn, 1e-8);
        EXPECT_EQ(rn, 4);
        std::cout << target << " " << tb << " " << rb << " " << sb
            << " " << tn << " " << rn << " " << sn << std::endl;
    }
    EXPECT_NEAR(d23::exactS(0.5), 0.5201144097172754, 1e-14);
}