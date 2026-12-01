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

namespace d8 {

    // 手算的右端：把真解 (1,2,3) 代进三行，得到 (5+eps, 6, 9)。
    Vector3 rightHand(double eps) {
        return Vector3(5.0 + eps, 6.0, 9.0);
    }

    // 相对误差：三个分量里差得最多的那个，除以真解最大分量 3。
    double relErr(const Vector3& got) {
        double e0 = std::fabs(got.x - 1.0);
        double e1 = std::fabs(got.y - 2.0);
        double e2 = std::fabs(got.z - 3.0);
        double m = (e0 > e1) ? e0 : e1;
        if (e2 > m) m = e2;
        return m / 3.0;
    }

} // namespace d8// 先确认矩阵本身不难算：行列式 eps-1 不接近 0，条件数约 12，与病态无关。
TEST(Day08Gaussian, MatrixItselfIsNotIllConditioned) {
    double eps = 1e-14;
    Matrix3 A = Matrix3::smallPivotMatrix(eps);
    double det = A.determinant();
    double cond = Matrix3::conditionNumberByRowSum(A);
    std::cout << std::scientific << std::setprecision(3);
    std::cout << "det = " << det << "   cond = " << cond << std::endl;
    EXPECT_NEAR(det, eps - 1.0, 1e-9);
    EXPECT_GT(std::fabs(det), 0.5);
    EXPECT_LT(cond, 20.0);
}

// eps 不小时两种写法都准，先证明这两个求解器本身没写错。
TEST(Day08Gaussian, BothWorkWhenPivotIsNormal) {
    double eps = 0.5;
    Matrix3 A = Matrix3::smallPivotMatrix(eps);
    Vector3 b = d8::rightHand(eps);
    double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
    double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
    std::cout << "eps=0.5   noPivot = " << noPivot
        << "   partialPivot = " << partial << std::endl;
    EXPECT_LT(noPivot, 1e-12);
    EXPECT_LT(partial, 1e-12);
}

// eps=1e-12：不选主元已经明显偏，选主元仍准，两者相差一百万倍以上。
TEST(Day08Gaussian, NoPivotDegradesAtSmallEps) {
    double eps = 1e-12;
    Matrix3 A = Matrix3::smallPivotMatrix(eps);
    Vector3 b = d8::rightHand(eps);
    double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
    double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
    std::cout << "eps=1e-12   noPivot = " << noPivot
        << "   partialPivot = " << partial << std::endl;
    EXPECT_GT(noPivot, 1e-6);
    EXPECT_LT(partial, 1e-9);
    EXPECT_GT(noPivot, partial * 1e6);
}

// eps=1e-14：不选主元第一个分量崩到约 0.977，选主元仍给出 1、2、3。
TEST(Day08Gaussian, PartialPivotStaysAccurate) {
    double eps = 1e-14;
    Matrix3 A = Matrix3::smallPivotMatrix(eps);
    Vector3 b = d8::rightHand(eps);
    Vector3 x1 = Matrix3::gaussNoPivot(A, b);
    Vector3 x2 = Matrix3::gaussPartialPivot(A, b);
    std::cout << "eps=1e-14   noPivot x0 = " << x1.x
        << "   partialPivot x0 = " << x2.x << std::endl;
    EXPECT_GT(d8::relErr(x1), 1e-3);
    EXPECT_LT(d8::relErr(x2), 1e-9);
    EXPECT_NEAR(x2.x, 1.0, 1e-9);
    EXPECT_NEAR(x2.y, 2.0, 1e-9);
    EXPECT_NEAR(x2.z, 3.0, 1e-9);
}

// 扫五档 eps 打印对照表：不选主元越来越差，选主元每一档都准。
TEST(Day08Gaussian, SweepEpsPrintsContrast) {
    std::cout << std::scientific << std::setprecision(3);
    std::cout << "eps         noPivot        partialPivot" << std::endl;
    double prev = 0.0;
    for (int k = 4; k <= 12; k += 2) {
        double eps = std::pow(10.0, -k);
        Matrix3 A = Matrix3::smallPivotMatrix(eps);
        Vector3 b = d8::rightHand(eps);
        double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
        double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
        std::cout << eps << "    " << noPivot << "    " << partial << std::endl;
        EXPECT_LT(partial, 1e-9);
        if (k > 4) EXPECT_GT(noPivot, prev);
        prev = noPivot;
    }
}

