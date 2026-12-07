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

//namespace d8 {
//
//    // 手算的右端：把真解 (1,2,3) 代进三行，得到 (5+eps, 6, 9)。
//    Vector3 rightHand(double eps) {
//        return Vector3(5.0 + eps, 6.0, 9.0);
//    }
//
//    // 相对误差：三个分量里差得最多的那个，除以真解最大分量 3。
//    double relErr(const Vector3& got) {
//        double e0 = std::fabs(got.x - 1.0);
//        double e1 = std::fabs(got.y - 2.0);
//        double e2 = std::fabs(got.z - 3.0);
//        double m = (e0 > e1) ? e0 : e1;
//        if (e2 > m) m = e2;
//        return m / 3.0;
//    }
//
//} // namespace d8// 先确认矩阵本身不难算：行列式 eps-1 不接近 0，条件数约 12，与病态无关。
//TEST(Day08Gaussian, MatrixItselfIsNotIllConditioned) {
//    double eps = 1e-14;
//    Matrix3 A = Matrix3::smallPivotMatrix(eps);
//    double det = A.determinant();
//    double cond = Matrix3::conditionNumberByRowSum(A);
//    std::cout << std::scientific << std::setprecision(3);
//    std::cout << "det = " << det << "   cond = " << cond << std::endl;
//    EXPECT_NEAR(det, eps - 1.0, 1e-9);
//    EXPECT_GT(std::fabs(det), 0.5);
//    EXPECT_LT(cond, 20.0);
//}
//
//// eps 不小时两种写法都准，先证明这两个求解器本身没写错。
//TEST(Day08Gaussian, BothWorkWhenPivotIsNormal) {
//    double eps = 0.5;
//    Matrix3 A = Matrix3::smallPivotMatrix(eps);
//    Vector3 b = d8::rightHand(eps);
//    double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
//    double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
//    std::cout << "eps=0.5   noPivot = " << noPivot
//        << "   partialPivot = " << partial << std::endl;
//    EXPECT_LT(noPivot, 1e-12);
//    EXPECT_LT(partial, 1e-12);
//}
//
//// eps=1e-12：不选主元已经明显偏，选主元仍准，两者相差一百万倍以上。
//TEST(Day08Gaussian, NoPivotDegradesAtSmallEps) {
//    double eps = 1e-12;
//    Matrix3 A = Matrix3::smallPivotMatrix(eps);
//    Vector3 b = d8::rightHand(eps);
//    double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
//    double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
//    std::cout << "eps=1e-12   noPivot = " << noPivot
//        << "   partialPivot = " << partial << std::endl;
//    EXPECT_GT(noPivot, 1e-6);
//    EXPECT_LT(partial, 1e-9);
//    EXPECT_GT(noPivot, partial * 1e6);
//}
//
//// eps=1e-14：不选主元第一个分量崩到约 0.977，选主元仍给出 1、2、3。
//TEST(Day08Gaussian, PartialPivotStaysAccurate) {
//    double eps = 1e-14;
//    Matrix3 A = Matrix3::smallPivotMatrix(eps);
//    Vector3 b = d8::rightHand(eps);
//    Vector3 x1 = Matrix3::gaussNoPivot(A, b);
//    Vector3 x2 = Matrix3::gaussPartialPivot(A, b);
//    std::cout << "eps=1e-14   noPivot x0 = " << x1.x
//        << "   partialPivot x0 = " << x2.x << std::endl;
//    EXPECT_GT(d8::relErr(x1), 1e-3);
//    EXPECT_LT(d8::relErr(x2), 1e-9);
//    EXPECT_NEAR(x2.x, 1.0, 1e-9);
//    EXPECT_NEAR(x2.y, 2.0, 1e-9);
//    EXPECT_NEAR(x2.z, 3.0, 1e-9);
//}
//
//// 扫五档 eps 打印对照表：不选主元越来越差，选主元每一档都准。
//TEST(Day08Gaussian, SweepEpsPrintsContrast) {
//    std::cout << std::scientific << std::setprecision(3);
//    std::cout << "eps         noPivot        partialPivot" << std::endl;
//    double prev = 0.0;
//    for (int k = 4; k <= 12; k += 2) {
//        double eps = std::pow(10.0, -k);
//        Matrix3 A = Matrix3::smallPivotMatrix(eps);
//        Vector3 b = d8::rightHand(eps);
//        double noPivot = d8::relErr(Matrix3::gaussNoPivot(A, b));
//        double partial = d8::relErr(Matrix3::gaussPartialPivot(A, b));
//        std::cout << eps << "    " << noPivot << "    " << partial << std::endl;
//        EXPECT_LT(partial, 1e-9);
//        if (k > 4) EXPECT_GT(noPivot, prev);
//        prev = noPivot;
//    }
//}


//namespace d9 {
//
//    // 造一个全整数的例子矩阵：它正好等于手算的 L 与 U 相乘，方便逐格核对。
//    Matrix3 exampleA() {
//        Matrix3 a;
//        a.m[0][0] = 2.0; a.m[0][1] = 1.0; a.m[0][2] = 1.0;
//        a.m[1][0] = 4.0; a.m[1][1] = 5.0; a.m[1][2] = 4.0;
//        a.m[2][0] = 6.0; a.m[2][1] = 6.0; a.m[2][2] = 9.0;
//        return a;
//    }
//
//    // 手算右端：把真解代进 A 的三行得到 b，不用任何求解器，是独立的参考答案。
//    Vector3 rightHandFor(double x0, double x1, double x2) {
//        return Vector3(2.0 * x0 + 1.0 * x1 + 1.0 * x2,
//            4.0 * x0 + 5.0 * x1 + 4.0 * x2,
//            6.0 * x0 + 6.0 * x1 + 9.0 * x2);
//    }
//
//    // 量一个解和真解差多少：三个分量里差得最多的那个。
//    double maxVecErr(const Vector3& got, double x0, double x1, double x2) {
//        double e0 = std::fabs(got.x - x0);
//        double e1 = std::fabs(got.y - x1);
//        double e2 = std::fabs(got.z - x2);
//        double m = (e0 > e1) ? e0 : e1;
//        if (e2 > m) m = e2;
//        return m;
//    }
//
//    // 量两个矩阵差多少：九个位置里差得最多的那个。
//    double maxMatErr(const Matrix3& got, const Matrix3& ref) {
//        double m = 0.0;
//        for (int i = 0; i < 3; ++i)
//            for (int j = 0; j < 3; ++j) {
//                double e = std::fabs(got.m[i][j] - ref.m[i][j]);
//                if (e > m) m = e;
//            }
//        return m;
//    }
//
//} // namespace d9
//  
// // 拆回去能还原原矩阵：L*U 与 A 逐格相同，L 对角为 1、U 下三角为 0，行列式 24。
//TEST(Day09LU, DecomposeReproducesA) {
//    Matrix3 A = d9::exampleA();
//    Matrix3 L, U;
//    long long ops = 0;
//    Matrix3::luDecompose(A, L, U, ops);
//    Matrix3 back = L * U;
//    std::cout << std::fixed << std::setprecision(3);
//    std::cout << "L and U (row by row, left is L, right is U):" << std::endl;
//    for (int i = 0; i < 3; ++i)
//        std::cout << "  " << L.m[i][0] << " " << L.m[i][1] << " " << L.m[i][2]
//        << "   |   " << U.m[i][0] << " " << U.m[i][1] << " " << U.m[i][2] << std::endl;
//    std::cout << "det = " << A.determinant()
//        << "   cond = " << Matrix3::conditionNumberByRowSum(A)
//        << "   L*U-A max diff = " << d9::maxMatErr(back, A) << std::endl;
//    EXPECT_LT(d9::maxMatErr(back, A), 1e-12);
//    EXPECT_DOUBLE_EQ(L.m[0][0], 1.0);
//    EXPECT_DOUBLE_EQ(L.m[1][1], 1.0);
//    EXPECT_DOUBLE_EQ(L.m[2][2], 1.0);
//    EXPECT_DOUBLE_EQ(U.m[1][0], 0.0);
//    EXPECT_DOUBLE_EQ(U.m[2][0], 0.0);
//    EXPECT_DOUBLE_EQ(U.m[2][1], 0.0);
//    EXPECT_DOUBLE_EQ(A.determinant(), 24.0);
//    EXPECT_EQ(ops, 8);
//}
//
//// 先顺着解再倒着解：b、y、x 三个量都是手算出来的，逐步核对，前代回代各 6 次乘除。
//TEST(Day09LU, ForwardThenBackGivesHandAnswer) {
//    Matrix3 A = d9::exampleA();
//    Matrix3 L, U;
//    long long ops = 0;
//    Matrix3::luDecompose(A, L, U, ops);
//    Vector3 b = d9::rightHandFor(1.0, 2.0, 3.0);
//    long long opsF = 0, opsB = 0;
//    Vector3 y = Matrix3::forwardSubstitute(L, b, opsF);
//    Vector3 x = Matrix3::backSubstitute(U, y, opsB);
//    std::cout << "b = " << b.x << " " << b.y << " " << b.z << std::endl;
//    std::cout << "y = " << y.x << " " << y.y << " " << y.z << std::endl;
//    std::cout << "x = " << x.x << " " << x.y << " " << x.z << std::endl;
//    EXPECT_DOUBLE_EQ(b.x, 7.0);
//    EXPECT_DOUBLE_EQ(b.y, 26.0);
//    EXPECT_DOUBLE_EQ(b.z, 45.0);
//    EXPECT_DOUBLE_EQ(y.x, 7.0);
//    EXPECT_DOUBLE_EQ(y.y, 12.0);
//    EXPECT_DOUBLE_EQ(y.z, 12.0);
//    EXPECT_LT(d9::maxVecErr(x, 1.0, 2.0, 3.0), 1e-12);
//    EXPECT_EQ(opsF, 6);
//    EXPECT_EQ(opsB, 6);
//}
//
//// 一次分解、三个不同右端：三个真解都能对上，分解只做了一次。
//TEST(Day09LU, OneFactorizationServesThreeRightHands) {
//    Matrix3 A = d9::exampleA();
//    Matrix3 L, U;
//    long long opsFactor = 0;
//    Matrix3::luDecompose(A, L, U, opsFactor);
//    double tx[3] = { 1.0, 2.0, -1.0 };
//    double ty[3] = { 2.0, 0.0, 1.0 };
//    double tz[3] = { 3.0, 1.0, 2.0 };
//    for (int k = 0; k < 3; ++k) {
//        Vector3 b = d9::rightHandFor(tx[k], ty[k], tz[k]);
//        long long opsSolve = 0;
//        Vector3 x = Matrix3::solveByLU(L, U, b, opsSolve);
//        std::cout << "case " << k << "  x = " << x.x << " " << x.y << " " << x.z
//            << "   opsSolve = " << opsSolve << std::endl;
//        EXPECT_LT(d9::maxVecErr(x, tx[k], ty[k], tz[k]), 1e-12);
//        EXPECT_EQ(opsSolve, 12);
//    }
//    EXPECT_EQ(opsFactor, 8);
//}
//
//// 拆一次多用几次到底省多少：把乘除次数数出来，复用比每个右端重新分解更省。
//TEST(Day09LU, ReuseSavesOperations) {
//    Matrix3 A = d9::exampleA();
//    Matrix3 L, U;
//    long long reuse = 0;
//    Matrix3::luDecompose(A, L, U, reuse);
//    for (int k = 0; k < 3; ++k) {
//        Vector3 b = d9::rightHandFor(1.0 + k, 2.0 - k, 3.0);
//        Matrix3::solveByLU(L, U, b, reuse);
//    }
//    long long refactor = 0;
//    for (int k = 0; k < 3; ++k) {
//        Matrix3 Lk, Uk;
//        Matrix3::luDecompose(A, Lk, Uk, refactor);
//        Vector3 b = d9::rightHandFor(1.0 + k, 2.0 - k, 3.0);
//        Matrix3::solveByLU(Lk, Uk, b, refactor);
//    }
//    long long factorOnly = 0;
//    Matrix3 L0, U0;
//    Matrix3::luDecompose(A, L0, U0, factorOnly);
//    std::cout << "reuse = " << reuse << "   refactor = " << refactor
//        << "   saved = " << (refactor - reuse)
//        << "   factor once = " << factorOnly << std::endl;
//    EXPECT_EQ(factorOnly, 8);
//    EXPECT_EQ(reuse, 44);
//    EXPECT_EQ(refactor, 60);
//    EXPECT_EQ(refactor - reuse, 2 * factorOnly);
//    EXPECT_LT(reuse, refactor);
//}
//
//// 与 Day08 两个现成函数对照：部分选主元消元解同一个方程组结果一致；小主元矩阵也能拆开。
//TEST(Day09LU, MatchesDay08GaussianAndSmallPivot) {
//    Matrix3 A = d9::exampleA();
//    Matrix3 L, U;
//    long long ops = 0;
//    Matrix3::luDecompose(A, L, U, ops);
//    Vector3 b = d9::rightHandFor(1.0, 2.0, 3.0);
//    Vector3 byLU = Matrix3::solveByLU(L, U, b, ops);
//    Vector3 byGauss = Matrix3::gaussPartialPivot(A, b);
//    std::cout << "byLU = " << byLU.x << " " << byLU.y << " " << byLU.z
//        << "   byGauss = " << byGauss.x << " " << byGauss.y << " " << byGauss.z << std::endl;
//    EXPECT_LT(d9::maxVecErr(byLU, byGauss.x, byGauss.y, byGauss.z), 1e-12);
//
//    // Day08 埋的例子：eps=0.5 时主元不为 0，不带选主元的 LU 一样能拆、能还原、能解对。
//    Matrix3 S = Matrix3::smallPivotMatrix(0.5);
//    Matrix3 LS, US;
//    long long opsS = 0;
//    Matrix3::luDecompose(S, LS, US, opsS);
//    Vector3 bS = Vector3(5.5, 6.0, 9.0);
//    Vector3 xS = Matrix3::solveByLU(LS, US, bS, opsS);
//    Vector3 gS = Matrix3::gaussPartialPivot(S, bS);
//    std::cout << "smallPivot  L*U-S max diff = " << d9::maxMatErr(LS * US, S)
//        << "   xS = " << xS.x << " " << xS.y << " " << xS.z << std::endl;
//    EXPECT_NEAR(S.determinant(), -0.5, 1e-12);
//    EXPECT_LT(d9::maxMatErr(LS * US, S), 1e-12);
//    EXPECT_LT(d9::maxVecErr(xS, 1.0, 2.0, 3.0), 1e-12);
//    EXPECT_LT(d9::maxVecErr(xS, gS.x, gS.y, gS.z), 1e-12);
//}


namespace d10 {

    // 造一个全整数的对称正定例子矩阵：它正好等于手算的 L 与 L 的转置相乘。
    Matrix3 exampleA() {
        Matrix3 a;
        a.m[0][0] = 4.0;  a.m[0][1] = 6.0;  a.m[0][2] = 4.0;
        a.m[1][0] = 6.0;  a.m[1][1] = 18.0; a.m[1][2] = 18.0;
        a.m[2][0] = 4.0;  a.m[2][1] = 18.0; a.m[2][2] = 24.0;
        return a;
    }

    // 造一个指定九个格子的矩阵，用来试三种不够格的情况。
    Matrix3 makeMatrix(double a00, double a01, double a02,
        double a10, double a11, double a12,
        double a20, double a21, double a22) {
        Matrix3 a;
        a.m[0][0] = a00; a.m[0][1] = a01; a.m[0][2] = a02;
        a.m[1][0] = a10; a.m[1][1] = a11; a.m[1][2] = a12;
        a.m[2][0] = a20; a.m[2][1] = a21; a.m[2][2] = a22;
        return a;
    }

    // 手算右端：把真解代进 A 的三行得到 b，不用任何求解器，是独立的参考答案。
    Vector3 rightHandFor(double x0, double x1, double x2) {
        return Vector3(4.0 * x0 + 6.0 * x1 + 4.0 * x2,
            6.0 * x0 + 18.0 * x1 + 18.0 * x2,
            4.0 * x0 + 18.0 * x1 + 24.0 * x2);
    }

    // 量一个解和真解差多少：三个分量里差得最多的那个。
    double maxVecErr(const Vector3& got, double x0, double x1, double x2) {
        double e0 = std::fabs(got.x - x0);
        double e1 = std::fabs(got.y - x1);
        double e2 = std::fabs(got.z - x2);
        double m = (e0 > e1) ? e0 : e1;
        if (e2 > m) m = e2;
        return m;
    }

    // 量两个矩阵差多少：九个位置里差得最多的那个。
    double maxMatErr(const Matrix3& got, const Matrix3& ref) {
        double m = 0.0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                double e = std::fabs(got.m[i][j] - ref.m[i][j]);
                if (e > m) m = e;
            }
        return m;
    }

    // 检查一个矩阵是不是全零：分解失败时 L 必须被清成这样。
    bool isAllZero(const Matrix3& a) {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (a.m[i][j] != 0.0) return false;
        return true;
    }

} // namespace d10
// 先验这个矩阵够不够格：对称、三个顺序主子式全正、行列式 144、条件数 69。
TEST(Day10Cholesky, GoodMatrixIsSymmetricAndPositiveDefinite) {
    Matrix3 A = d10::exampleA();
    double d2 = A.m[0][0] * A.m[1][1] - A.m[0][1] * A.m[1][0];
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "D1 = " << A.m[0][0] << "   D2 = " << d2
        << "   D3 = det = " << A.determinant()
        << "   cond = " << Matrix3::conditionNumberByRowSum(A) << std::endl;
    EXPECT_TRUE(Matrix3::isSymmetric(A, 1e-12));
    EXPECT_TRUE(Matrix3::isPositiveDefiniteByMinors(A));
    EXPECT_DOUBLE_EQ(A.m[0][0], 4.0);
    EXPECT_DOUBLE_EQ(d2, 36.0);
    EXPECT_DOUBLE_EQ(A.determinant(), 144.0);
    EXPECT_LT(Matrix3::conditionNumberByRowSum(A), 100.0);
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < i; ++j)
            EXPECT_DOUBLE_EQ(A.m[i][j], A.m[j][i]);
}

// 拆回去能还原原矩阵：L 乘 L 的转置逐格等于 A，六个格子全整数，分解恰好 7 次乘除。
TEST(Day10Cholesky, DecomposeReproducesA) {
    Matrix3 A = d10::exampleA();
    Matrix3 L;
    long long ops = 0;
    bool ok = Matrix3::choleskyDecompose(A, L, ops);
    Matrix3 back = L * L.transpose();
    std::cout << "ok = " << ok << "   ops = " << ops << std::endl;
    std::cout << "L (row by row):" << std::endl;
    for (int i = 0; i < 3; ++i)
        std::cout << "  " << L.m[i][0] << " " << L.m[i][1] << " " << L.m[i][2] << std::endl;
    std::cout << "L*Lt-A max diff = " << d10::maxMatErr(back, A) << std::endl;
    EXPECT_TRUE(ok);
    EXPECT_DOUBLE_EQ(L.m[0][0], 2.0);
    EXPECT_DOUBLE_EQ(L.m[1][0], 3.0);
    EXPECT_DOUBLE_EQ(L.m[1][1], 3.0);
    EXPECT_DOUBLE_EQ(L.m[2][0], 2.0);
    EXPECT_DOUBLE_EQ(L.m[2][1], 4.0);
    EXPECT_DOUBLE_EQ(L.m[2][2], 2.0);
    EXPECT_DOUBLE_EQ(L.m[0][1], 0.0);
    EXPECT_DOUBLE_EQ(L.m[0][2], 0.0);
    EXPECT_DOUBLE_EQ(L.m[1][2], 0.0);
    EXPECT_LT(d10::maxMatErr(back, A), 1e-12);
    EXPECT_EQ(ops, 7);
}

// 先顺着解再倒着解：b、y、x 都是手算的，前代回代各 6 次；三组真解都能解回。
TEST(Day10Cholesky, SolveGivesHandAnswer) {
    Matrix3 A = d10::exampleA();
    Matrix3 L;
    long long ops = 0;
    EXPECT_TRUE(Matrix3::choleskyDecompose(A, L, ops));
    Vector3 b = d10::rightHandFor(1.0, 2.0, 3.0);
    long long opsF = 0, opsB = 0;
    Vector3 y = Matrix3::forwardSubstitute(L, b, opsF);
    Vector3 x = Matrix3::backSubstitute(L.transpose(), y, opsB);
    std::cout << "b = " << b.x << " " << b.y << " " << b.z << std::endl;
    std::cout << "y = " << y.x << " " << y.y << " " << y.z << std::endl;
    std::cout << "x = " << x.x << " " << x.y << " " << x.z << std::endl;
    EXPECT_DOUBLE_EQ(b.x, 28.0);
    EXPECT_DOUBLE_EQ(b.y, 96.0);
    EXPECT_DOUBLE_EQ(b.z, 112.0);
    EXPECT_DOUBLE_EQ(y.x, 14.0);
    EXPECT_DOUBLE_EQ(y.y, 18.0);
    EXPECT_DOUBLE_EQ(y.z, 6.0);
    EXPECT_LT(d10::maxVecErr(x, 1.0, 2.0, 3.0), 1e-12);
    EXPECT_EQ(opsF, 6);
    EXPECT_EQ(opsB, 6);

    double tx[3] = { 1.0, 2.0, -1.0 };
    double ty[3] = { 2.0, 0.0, 1.0 };
    double tz[3] = { 3.0, 1.0, 2.0 };
    for (int k = 0; k < 3; ++k) {
        Vector3 bk = d10::rightHandFor(tx[k], ty[k], tz[k]);
        long long opsSolve = 0;
        Vector3 xk = Matrix3::solveByCholesky(L, bk, opsSolve);
        std::cout << "case " << k << "  x = " << xk.x << " " << xk.y << " " << xk.z
            << "   opsSolve = " << opsSolve << std::endl;
        EXPECT_LT(d10::maxVecErr(xk, tx[k], ty[k], tz[k]), 1e-12);
        EXPECT_EQ(opsSolve, 12);
    }
}

// 三种不够格的矩阵都要被明确挡住：返回 false 且 L 被清零，不硬开方。
TEST(Day10Cholesky, BadMatricesAreRejected) {
    // 不对称：把 a01 从 6 改成 7，第一道检查就该挡住，一次乘除都不做。
    Matrix3 skew = d10::makeMatrix(4.0, 7.0, 4.0,
        6.0, 18.0, 18.0,
        4.0, 18.0, 24.0);
    Matrix3 L1;
    long long ops1 = 0;
    bool ok1 = Matrix3::choleskyDecompose(skew, L1, ops1);
    std::cout << "skew: ok = " << ok1 << "   ops = " << ops1 << std::endl;
    EXPECT_FALSE(ok1);
    EXPECT_FALSE(Matrix3::isSymmetric(skew, 1e-12));
    EXPECT_TRUE(d10::isAllZero(L1));
    EXPECT_EQ(ops1, 0);

    // 对称但不定：D2 = -3，j=1 时开方参数 1 - 2*2 = -3，第二道检查挡住。
    Matrix3 indef = d10::makeMatrix(1.0, 2.0, 2.0,
        2.0, 1.0, 2.0,
        2.0, 2.0, 1.0);
    Matrix3 L2;
    long long ops2 = 0;
    bool ok2 = Matrix3::choleskyDecompose(indef, L2, ops2);
    std::cout << "indefinite: ok = " << ok2 << "   det = " << indef.determinant()
        << "   ops = " << ops2 << std::endl;
    EXPECT_FALSE(ok2);
    EXPECT_FALSE(Matrix3::isPositiveDefiniteByMinors(indef));
    EXPECT_TRUE(d10::isAllZero(L2));

    // 半正定（三行全 1，不可逆）：j=1 时开方参数 1 - 1*1 = 0，同样挡住。
    Matrix3 semi = d10::makeMatrix(1.0, 1.0, 1.0,
        1.0, 1.0, 1.0,
        1.0, 1.0, 1.0);
    Matrix3 L3;
    long long ops3 = 0;
    bool ok3 = Matrix3::choleskyDecompose(semi, L3, ops3);
    std::cout << "semi-definite: ok = " << ok3 << "   det = " << semi.determinant()
        << "   ops = " << ops3 << std::endl;
    EXPECT_FALSE(ok3);
    EXPECT_FALSE(Matrix3::isPositiveDefiniteByMinors(semi));
    EXPECT_TRUE(d10::isAllZero(L3));
}

// 更省在哪：同一个 A，Cholesky 存 6 个数、分解 7 次；LU 存 9 个数、分解 8 次。// 三种解法（Cholesky / LU / 部分选主元消元）解同一个方程组应当一致。
TEST(Day10Cholesky, CheaperThanLUAndMatchesOtherSolvers) {
    Matrix3 A = d10::exampleA();
    Matrix3 L;
    long long opsC = 0;
    EXPECT_TRUE(Matrix3::choleskyDecompose(A, L, opsC));
    Matrix3 Lu, Uu;
    long long opsL = 0;
    Matrix3::luDecompose(A, Lu, Uu, opsL);

    Vector3 b = d10::rightHandFor(1.0, 2.0, 3.0);
    long long o1 = 0, o2 = 0;
    Vector3 byCh = Matrix3::solveByCholesky(L, b, o1);
    Vector3 byLU = Matrix3::solveByLU(Lu, Uu, b, o2);
    Vector3 byGauss = Matrix3::gaussPartialPivot(A, b);
    std::cout << "cholesky: stored = 6   factor ops = " << opsC << std::endl;
    std::cout << "lu:       stored = 9   factor ops = " << opsL << std::endl;
    std::cout << "byCh = " << byCh.x << " " << byCh.y << " " << byCh.z
        << "   byLU = " << byLU.x << " " << byLU.y << " " << byLU.z
        << "   byGauss = " << byGauss.x << " " << byGauss.y << " " << byGauss.z << std::endl;
    EXPECT_EQ(opsC, 7);
    EXPECT_EQ(opsL, 8);
    EXPECT_LT(opsC, opsL);
    EXPECT_LT(d10::maxVecErr(byCh, byLU.x, byLU.y, byLU.z), 1e-12);
    EXPECT_LT(d10::maxVecErr(byCh, byGauss.x, byGauss.y, byGauss.z), 1e-12);
    EXPECT_LT(d10::maxMatErr(L * L.transpose(), A), 1e-12);
    EXPECT_LT(d10::maxMatErr(Lu * Uu, A), 1e-12);
}


// [D11] 
namespace d11 {

    // 造今天的全整数不定例子矩阵：它正好等于手算的 L、D、L 的转置相乘。
    Matrix3 indefiniteA() {
        Matrix3 a;
        a.m[0][0] = 4.0;  a.m[0][1] = 8.0;  a.m[0][2] = 12.0;
        a.m[1][0] = 8.0;  a.m[1][1] = 13.0; a.m[1][2] = 12.0;
        a.m[2][0] = 12.0; a.m[2][1] = 12.0; a.m[2][2] = -7.0;
        return a;
    }

    // 造一个指定九个格子的矩阵，用来试三种不够格和两种半正定。
    Matrix3 makeMatrix(double a00, double a01, double a02,
        double a10, double a11, double a12,
        double a20, double a21, double a22) {
        Matrix3 a;
        a.m[0][0] = a00; a.m[0][1] = a01; a.m[0][2] = a02;
        a.m[1][0] = a10; a.m[1][1] = a11; a.m[1][2] = a12;
        a.m[2][0] = a20; a.m[2][1] = a21; a.m[2][2] = a22;
        return a;
    }

    // 手算右端：把真解代进 A 的三行得到 b，不用任何求解器，是独立的参考答案。
    Vector3 rightHandFor(double x0, double x1, double x2) {
        return Vector3(4.0 * x0 + 8.0 * x1 + 12.0 * x2,
            8.0 * x0 + 13.0 * x1 + 12.0 * x2,
            12.0 * x0 + 12.0 * x1 - 7.0 * x2);
    }

    // 量一个解和真解差多少：三个分量里差得最多的那个。
    double maxVecErr(const Vector3& got, double x0, double x1, double x2) {
        double e0 = std::fabs(got.x - x0);
        double e1 = std::fabs(got.y - x1);
        double e2 = std::fabs(got.z - x2);
        double m = (e0 > e1) ? e0 : e1;
        if (e2 > m) m = e2;
        return m;
    }

    // 量两个矩阵差多少：九个位置里差得最多的那个。
    double maxMatErr(const Matrix3& got, const Matrix3& ref) {
        double m = 0.0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                double e = std::fabs(got.m[i][j] - ref.m[i][j]);
                if (e > m) m = e;
            }
        return m;
    }

    // 检查一个矩阵是不是全零：分解失败时 L 必须被清成这样。
    bool isAllZero(const Matrix3& a) {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (a.m[i][j] != 0.0) return false;
        return true;
    }

    // 还原：把 L、D、L 的转置乘回去，看是不是等于原来的 A。
    Matrix3 reconstruct(const Matrix3& L, const double d[3]) {
        Matrix3 LD;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) LD.m[i][j] = L.m[i][j] * d[j];
        return LD * L.transpose();
    }

    // 行列式的独立尺子：L 的对角全是 1，所以 det A 就等于 D 三个对角相乘。
    double detFromD(const double d[3]) {
        return d[0] * d[1] * d[2];
    }

} // namespace d11// 第一题：这个矩阵确实是不定的，Day10 的 Cholesky 挡住它，今天的不开方拆法能拆开。
TEST(Day11LDL, IndefiniteIsRejectedByCholeskyButWorksHere) {
    Matrix3 A = d11::indefiniteA();
    Matrix3 Lc;
    long long opsC = 0;
    EXPECT_FALSE(Matrix3::choleskyDecompose(A, Lc, opsC));
    EXPECT_FALSE(Matrix3::isPositiveDefiniteByMinors(A));

    Matrix3 L;
    double d[3] = { 0.0, 0.0, 0.0 };
    long long ops = 0;
    EXPECT_TRUE(Matrix3::ldlDecompose(A, L, d, ops));
    EXPECT_EQ(ops, 11);
    EXPECT_DOUBLE_EQ(d[0], 4.0);
    EXPECT_DOUBLE_EQ(d[1], -3.0);
    EXPECT_DOUBLE_EQ(d[2], 5.0);

    int neg = -1, zero = -1;
    Matrix3::diagonalSigns(d, neg, zero);
    EXPECT_EQ(neg, 1);
    EXPECT_EQ(zero, 0);
    EXPECT_DOUBLE_EQ(A.determinant(), -60.0);
    EXPECT_DOUBLE_EQ(d11::detFromD(d), -60.0);
    EXPECT_LT(d11::maxMatErr(d11::reconstruct(L, d), A), 1e-12);
    std::cout << "D11 indefinite: d = " << d[0] << " " << d[1] << " " << d[2]
        << "  chol ops = " << opsC << "  ldl ops = " << ops << std::endl;
}

// 第二题：还原、三组手算右端、每右端 9 次乘除，并与 Day09 的 LU 解同一个方程组对照。
TEST(Day11LDL, ReproducesAAndSolvesThreeRightHands) {
    Matrix3 A = d11::indefiniteA();
    Matrix3 L;
    double d[3] = { 0.0, 0.0, 0.0 };
    long long ops = 0;
    ASSERT_TRUE(Matrix3::ldlDecompose(A, L, d, ops));
    EXPECT_LT(d11::maxMatErr(d11::reconstruct(L, d), A), 1e-12);

    Matrix3 Lu, Uu;
    long long opsLU = 0;
    Matrix3::luDecompose(A, Lu, Uu, opsLU);

    double truths[3][3] = { { 2.0, 3.0, 4.0 },{ 3.0, -2.0, 5.0 },{ -3.0, 5.0, -2.0 } };
    for (int k = 0; k < 3; ++k) {
        Vector3 b = d11::rightHandFor(truths[k][0], truths[k][1], truths[k][2]);
        Vector3 x;
        long long os = 0;
        EXPECT_TRUE(Matrix3::solveByLDL(L, d, b, x, os));
        EXPECT_EQ(os, 9);
        EXPECT_LT(d11::maxVecErr(x, truths[k][0], truths[k][1], truths[k][2]), 1e-12);

        long long osLU = 0;
        Vector3 byLU = Matrix3::solveByLU(Lu, Uu, b, osLU);
        EXPECT_LT(d11::maxVecErr(byLU, truths[k][0], truths[k][1], truths[k][2]), 1e-12);
        std::cout << "D11 rhs " << k << ": x = " << x.x << " " << x.y << " " << x.z
            << "  ops = " << os << std::endl;
    }
    EXPECT_EQ(ops, 11);
}

// 第三题：Day10 挡住的不定矩阵今天能拆开；不对称仍然 0 次乘除就被挡住。
TEST(Day11LDL, Day10RejectedCasesNowHandledOrReported) {
    Matrix3 bad = d11::makeMatrix(1.0, 2.0, 2.0, 2.0, 1.0, 2.0, 2.0, 2.0, 1.0);
    EXPECT_FALSE(Matrix3::isPositiveDefiniteByMinors(bad));
    Matrix3 L;
    double d[3] = { 0.0, 0.0, 0.0 };
    long long ops = 0;
    EXPECT_TRUE(Matrix3::ldlDecompose(bad, L, d, ops));
    EXPECT_DOUBLE_EQ(d[0], 1.0);
    EXPECT_DOUBLE_EQ(d[1], -3.0);
    EXPECT_NEAR(d[2], -5.0 / 3.0, 1e-12);
    EXPECT_NEAR(d11::detFromD(d), 5.0, 1e-12);
    EXPECT_LT(d11::maxMatErr(d11::reconstruct(L, d), bad), 1e-12);
    int neg = -1, zero = -1;
    Matrix3::diagonalSigns(d, neg, zero);
    EXPECT_EQ(neg, 2);
    EXPECT_EQ(zero, 0);

    Matrix3 ns = d11::makeMatrix(4.0, 7.0, 4.0, 6.0, 18.0, 18.0, 4.0, 18.0, 24.0);
    Matrix3 Lns;
    double dns[3] = { 0.0, 0.0, 0.0 };
    long long opsNs = 0;
    EXPECT_FALSE(Matrix3::ldlDecompose(ns, Lns, dns, opsNs));
    EXPECT_EQ(opsNs, 0);
    EXPECT_TRUE(d11::isAllZero(Lns));
    std::cout << "D11 day10-bad: d = " << d[0] << " " << d[1] << " " << d[2]
        << "  det = " << d11::detFromD(d) << std::endl;
}

// 第四题：两种半正定。零在最后一列分解成功但求解必须报出；零在中间分解当场报算不动。
TEST(Day11LDL, ZeroDiagonalIsReportedNotDivided) {
    Matrix3 A1 = d11::makeMatrix(4.0, 8.0, 12.0, 8.0, 25.0, 60.0, 12.0, 60.0, 180.0);
    Matrix3 L1;
    double d1[3] = { 0.0, 0.0, 0.0 };
    long long ops1 = 0;
    EXPECT_TRUE(Matrix3::ldlDecompose(A1, L1, d1, ops1));
    EXPECT_EQ(ops1, 11);
    EXPECT_DOUBLE_EQ(A1.determinant(), 0.0);
    EXPECT_DOUBLE_EQ(d11::detFromD(d1), 0.0);
    int neg = -1, zero = -1;
    Matrix3::diagonalSigns(d1, neg, zero);
    EXPECT_EQ(neg, 0);
    EXPECT_EQ(zero, 1);
    // 这里只给一个右端占位：D 里有零时求解会在用到它之前就返回 false，b 的具体数值不影响结果。
    Vector3 b1 = Vector3(1.0, 2.0, 3.0);
    Vector3 x1;
    long long os1 = 0;
    EXPECT_FALSE(Matrix3::solveByLDL(L1, d1, b1, x1, os1));
    EXPECT_EQ(os1, 0);
    EXPECT_DOUBLE_EQ(x1.x, 0.0);
    EXPECT_DOUBLE_EQ(x1.y, 0.0);
    EXPECT_DOUBLE_EQ(x1.z, 0.0);

    Matrix3 A2 = d11::makeMatrix(4.0, 8.0, 12.0, 8.0, 16.0, 24.0, 12.0, 24.0, 41.0);
    Matrix3 L2;
    double d2[3] = { 0.0, 0.0, 0.0 };
    long long ops2 = 0;
    EXPECT_FALSE(Matrix3::ldlDecompose(A2, L2, d2, ops2));
    EXPECT_EQ(ops2, 4);
    EXPECT_TRUE(d11::isAllZero(L2));
    EXPECT_DOUBLE_EQ(d2[0], 0.0);
    EXPECT_DOUBLE_EQ(d2[1], 0.0);
    EXPECT_DOUBLE_EQ(d2[2], 0.0);
    std::cout << "D11 half: last-zero ops = " << ops1
        << "  middle-zero ops = " << ops2 << std::endl;
}

// 第五题：把「去掉开方」计成整数。同一个正定矩阵，Cholesky 与今天的分解、求解对照。
TEST(Day11LDL, NoSqrtAndOperationCount) {
    Matrix3 A = d10::exampleA();
    Matrix3 Lc;
    long long opsC = 0;
    ASSERT_TRUE(Matrix3::choleskyDecompose(A, Lc, opsC));
    Matrix3 L;
    double d[3] = { 0.0, 0.0, 0.0 };
    long long opsL = 0;
    ASSERT_TRUE(Matrix3::ldlDecompose(A, L, d, opsL));
    EXPECT_EQ(opsC, 7);
    EXPECT_EQ(opsL, 11);
    EXPECT_DOUBLE_EQ(d[0], 4.0);
    EXPECT_DOUBLE_EQ(d[1], 9.0);
    EXPECT_DOUBLE_EQ(d[2], 4.0);
    EXPECT_LT(d11::maxMatErr(d11::reconstruct(L, d), A), 1e-12);

    Vector3 b = d10::rightHandFor(1.0, 2.0, 3.0);
    Vector3 x;
    long long os = 0;
    EXPECT_TRUE(Matrix3::solveByLDL(L, d, b, x, os));
    EXPECT_EQ(os, 9);
    long long osC = 0;
    Vector3 byCh = Matrix3::solveByCholesky(Lc, b, osC);
    EXPECT_EQ(osC, 12);
    EXPECT_LT(d11::maxVecErr(x, 1.0, 2.0, 3.0), 1e-12);
    EXPECT_LT(d11::maxVecErr(x, byCh.x, byCh.y, byCh.z), 1e-12);
    std::cout << "D11 cost: chol factor = " << opsC << " + 3 sqrt, ldl factor = " << opsL
        << " + 0 sqrt, solve = " << os << " vs " << osC << std::endl;
}


namespace d12 {

    // 造今天的三行：都从 (2,2,2) 出发，只把第 2、第 3 个分量各挪一点点 eps。
    Matrix3 threeDirections(double eps) {
        Matrix3 a;
        a.m[0][0] = 2.0; a.m[0][1] = 2.0;       a.m[0][2] = 2.0;
        a.m[1][0] = 2.0; a.m[1][1] = 2.0 + eps; a.m[1][2] = 2.0;
        a.m[2][0] = 2.0; a.m[2][1] = 2.0;       a.m[2][2] = 2.0 + eps;
        return a;
    }

    // 手算的精确正交单位方向，当独立尺子：三行两两垂直、每行长度 1。
    Matrix3 exactBasis() {
        double r3 = std::sqrt(3.0), r6 = std::sqrt(6.0), r2 = std::sqrt(2.0);
        Matrix3 q;
        q.m[0][0] = 1.0 / r3;  q.m[0][1] = 1.0 / r3; q.m[0][2] = 1.0 / r3;
        q.m[1][0] = -1.0 / r6; q.m[1][1] = 2.0 / r6; q.m[1][2] = -1.0 / r6;
        q.m[2][0] = -1.0 / r2; q.m[2][1] = 0.0;      q.m[2][2] = 1.0 / r2;
        return q;
    }

    // 逐格最大差：两个矩阵对应位置差得最多是多少。
    double maxMatErr(const Matrix3& a, const Matrix3& b) {
        double e = 0.0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                double t = std::fabs(a.m[i][j] - b.m[i][j]);
                if (t > e) e = t;
            }
        return e;
    }

} // namespace d12
  
// 第一题：方向离得远时，两种掰法都掰得够垂直，结果几乎一样。
TEST(Day12Gram, BothWorkWhenDirectionsAreFarApart) {
    Matrix3 A = d12::threeDirections(0.5);
    long long opsC = 0, opsM = 0;
    Matrix3 qC = Matrix3::gramSchmidtClassical(A, opsC);
    Matrix3 qM = Matrix3::gramSchmidtModified(A, opsM);
    double eC = Matrix3::orthogonalityError(qC);
    double eM = Matrix3::orthogonalityError(qM);
    EXPECT_LT(eC, 1e-12);
    EXPECT_LT(eM, 1e-12);
    EXPECT_TRUE(qC.isOrthogonal());
    EXPECT_TRUE(qM.isOrthogonal());
    EXPECT_LT(d12::maxMatErr(qC, qM), 1e-12);
    std::cout << "D12 far: cgs = " << eC << "  mgs = " << eM << std::endl;
}

// 第二题：手算的精确基自己够垂直；修正掰法贴着它，经典掰法偏得明显。
TEST(Day12Gram, ExactBasisAndModifiedAgree) {
    Matrix3 Q = d12::exactBasis();
    EXPECT_LT(Matrix3::orthogonalityError(Q), 1e-15);
    EXPECT_TRUE(Q.isOrthogonal());
    Matrix3 A = d12::threeDirections(1e-5);
    long long opsC = 0, opsM = 0;
    Matrix3 qC = Matrix3::gramSchmidtClassical(A, opsC);
    Matrix3 qM = Matrix3::gramSchmidtModified(A, opsM);
    EXPECT_LT(d12::maxMatErr(qM, Q), 1e-8);
    EXPECT_GT(d12::maxMatErr(qC, Q), 1e-5);
    std::cout << "D12 basis: mgs diff = " << d12::maxMatErr(qM, Q)
        << "  cgs diff = " << d12::maxMatErr(qC, Q) << std::endl;
}

// 第三题：三个方向几乎重合时，经典掰法明显不够垂直，修正掰法仍然够。
TEST(Day12Gram, ClassicalLosesOrthogonalityAtSmallEps) {
    Matrix3 A = d12::threeDirections(1e-5);
    long long opsC = 0, opsM = 0;
    Matrix3 qC = Matrix3::gramSchmidtClassical(A, opsC);
    Matrix3 qM = Matrix3::gramSchmidtModified(A, opsM);
    double eC = Matrix3::orthogonalityError(qC);
    double eM = Matrix3::orthogonalityError(qM);
    EXPECT_GT(eC, 1e-5);
    EXPECT_LT(eM, 1e-9);
    EXPECT_GT(eC / eM, 1e4);
    EXPECT_FALSE(qC.isOrthogonal());
    EXPECT_TRUE(qM.isOrthogonal());
    std::cout << "D12 near: cgs = " << eC << "  mgs = " << eM
        << "  ratio = " << eC / eM << std::endl;
    std::cout << "D12 q2: cgs = " << qC.m[2][0] << " " << qC.m[2][1] << " " << qC.m[2][2]
        << "  mgs = " << qM.m[2][0] << " " << qM.m[2][1] << " " << qM.m[2][2] << std::endl;
}

// 第四题：两种掰法乘除次数一样，都是 36 次；行列式与条件数也一并核对。
TEST(Day12Gram, OperationCountIsTheSame) {
    Matrix3 A = d12::threeDirections(1e-5);
    long long opsC = 0, opsM = 0;
    Matrix3 qC = Matrix3::gramSchmidtClassical(A, opsC);
    Matrix3 qM = Matrix3::gramSchmidtModified(A, opsM);
    EXPECT_EQ(opsC, 36);
    EXPECT_EQ(opsM, 36);
    EXPECT_NEAR(A.determinant(), 2e-10, 1e-16);
    double cond = Matrix3::conditionNumberByRowSum(A);
    EXPECT_NEAR(cond, 2.4e6, 1e4);
    std::cout << "D12 cost: cgs ops = " << opsC << " + 3 sqrt, mgs ops = " << opsM
        << " + 3 sqrt, det = " << A.determinant() << ", cond = " << cond << std::endl;
}

// 第五题：把 eps 从大到小扫一遍，看两种掰法拉开多少；再用 Day04 的病态矩阵交叉对照。
TEST(Day12Gram, SweepEpsPrintsContrast) {
    const double epsList[5] = { 1e-3, 1e-4, 1e-5, 1e-6, 1e-7 };
    for (int n = 0; n < 5; ++n) {
        Matrix3 A = d12::threeDirections(epsList[n]);
        long long opsC = 0, opsM = 0;
        Matrix3 qC = Matrix3::gramSchmidtClassical(A, opsC);
        Matrix3 qM = Matrix3::gramSchmidtModified(A, opsM);
        double eC = Matrix3::orthogonalityError(qC);
        double eM = Matrix3::orthogonalityError(qM);
        EXPECT_GT(eC, eM);
        std::cout << "D12 sweep: eps = " << epsList[n] << "  cgs = " << eC
            << "  mgs = " << eM << "  ratio = " << eC / eM << std::endl;
    }
    Matrix3 A4 = Matrix3::nearlySingular(1e-5);
    long long o4c = 0, o4m = 0;
    Matrix3 q4c = Matrix3::gramSchmidtClassical(A4, o4c);
    Matrix3 q4m = Matrix3::gramSchmidtModified(A4, o4m);
    double e4c = Matrix3::orthogonalityError(q4c);
    double e4m = Matrix3::orthogonalityError(q4m);
    EXPECT_GT(e4c, e4m * 100.0);
    std::cout << "D12 day04: cgs = " << e4c << "  mgs = " << e4m << std::endl;
}


namespace d13 {

    // 由主例子的第一行造出第一面镜子 H，并把 v、beta、alpha 交回去，供第一题逐项核对。
    Matrix3 firstMirror(const Matrix3& a, double v[3], double& beta, double& alpha) {
        double x[3] = { a.m[0][0], a.m[0][1], a.m[0][2] };
        double s = 0.0;
        for (int i = 0; i < 3; ++i) s = s + x[i] * x[i];
        double len = std::sqrt(s);
        alpha = (x[0] > 0.0) ? -len : len;
        for (int i = 0; i < 3; ++i) v[i] = x[i];
        v[0] = x[0] - alpha;
        double vv = 0.0;
        for (int i = 0; i < 3; ++i) vv = vv + v[i] * v[i];
        beta = 2.0 / vv;
        Vector3 vv3 = Vector3(v[0], v[1], v[2]);
        return Matrix3::householderMirror(vv3, beta);
    }

    // 允许整行反号后逐格量差：镜面反射会把方向翻过去，正负不算错，只看方向对不对。
    double basisErrorAllowSign(const Matrix3& got, const Matrix3& exact) {
        double e = 0.0;
        for (int i = 0; i < 3; ++i) {
            double plus = 0.0, minus = 0.0;
            for (int j = 0; j < 3; ++j) {
                double p = std::fabs(got.m[i][j] - exact.m[i][j]);
                double m = std::fabs(got.m[i][j] + exact.m[i][j]);
                if (p > plus) plus = p;
                if (m > minus) minus = m;
            }
            double t = (plus < minus) ? plus : minus;
            if (t > e) e = t;
        }
        return e;
    }

} // namespace d13

//TEST(Day12Gram, BothWorkWhenDirectionsAreFarApart1) {
//    double arr[3][3];
//	arr[0][0] = 0.0; arr[0][1] = 3.0;arr[0][2] = 1.0;
//	arr[1][0] = 0.0; arr[1][1] = 4.0;arr[1][2] = 2.0;
//	arr[2][0] = 2.0; arr[2][1] = 1.0;arr[2][2] = 2.0;
//    Matrix3 A = Matrix3(arr);
//    Matrix3 q;
//    Matrix3 r;
//    long long ops = 0;
//    A.householderQR(A, q, r, ops);
//    double a = 0.1;
//}

// 第一题：镜子本身是不是一面真镜子：对称、正交、行列式为负 1、保持长度、把 x 翻到坐标轴上。
TEST(Day13Householder, MirrorIsOrthogonalAndKeepsLength) {
    Matrix3 A = d12::threeDirections(1e-5);
    double v[3] = { 0.0, 0.0, 0.0 };
    double beta = 0.0, alpha = 0.0;
    Matrix3 H = d13::firstMirror(A, v, beta, alpha);
    double x[3] = { A.m[0][0], A.m[0][1], A.m[0][2] };

    // 对称：H 与它的转置逐格相等。
    Matrix3 Ht = H.transpose();
    double sym = 0.0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (std::fabs(H.m[i][j] - Ht.m[i][j]) > sym) sym = std::fabs(H.m[i][j] - Ht.m[i][j]);
    EXPECT_LT(sym, 1e-15);

    // 正交：H 乘 H 的转置减单位阵，最大偏离接近机器精度。
    Matrix3 HH = H * Ht;
    double orth = 0.0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            double t = std::fabs(HH.m[i][j] - ((i == j) ? 1.0 : 0.0));
            if (t > orth) orth = t;
        }
    EXPECT_LT(orth, 1e-15);
    EXPECT_NEAR(H.determinant(), -1.0, 1e-12);

    // 保持长度：任意方向 u 被翻过去，长度一点不变。
    Vector3 u = Vector3(2.0, 3.0, -4.0);
    Vector3 Hu = H * u;
    EXPECT_NEAR(Hu.length(), u.length(), 1e-12);

    // 把 x 翻到坐标轴上：第一个分量是 alpha，另外两个是 0。
    Vector3 xv = Vector3(x[0], x[1], x[2]);
    Vector3 Hx = H * xv;
    EXPECT_NEAR(Hx.x, alpha, 1e-12);
    EXPECT_NEAR(Hx.y, 0.0, 1e-12);
    EXPECT_NEAR(Hx.z, 0.0, 1e-12);
    std::cout << "D13 mirror: v = (" << v[0] << "," << v[1] << "," << v[2]
        << ")  beta = " << beta << "  alpha = " << alpha
        << "  det = " << H.determinant() << std::endl;
}

// 第二题：两面镜子确实把该消的消干净，还原关系成立，乘除次数是 31。
TEST(Day13Householder, QRReproducesTheOriginalMatrix) {
    Matrix3 A = d12::threeDirections(1e-5);
    Matrix3 q, r;
    long long ops = 0;
    Matrix3::householderQR(A, q, r, ops);
    EXPECT_EQ(ops, 31);
    EXPECT_LT(Matrix3::lowerTriangleResidual(r), 1e-12);
    // q 乘 A 的转置应当等于 r：这是 QR 分解的还原关系。
    Matrix3 back = q * A.transpose();
    EXPECT_LT(d12::maxMatErr(back, r), 1e-12);
    std::cout << "D13 qr: ops = " << ops
        << "  lower = " << Matrix3::lowerTriangleResidual(r)
        << "  err = " << Matrix3::orthogonalityError(q)
        << "  r diag = " << r.m[0][0] << ", " << r.m[1][1] << ", " << r.m[2][2] << std::endl;
}

// 第三题：同一把尺子量三种方法，这是总计划「和第 12 天的正交性数字摆在一起」的落点。
TEST(Day13Householder, SameRulerThreeWays) {
    Matrix3 A = d12::threeDirections(1e-5);
    long long oC = 0, oM = 0, oH = 0;
    Matrix3 qC = Matrix3::gramSchmidtClassical(A, oC);
    Matrix3 qM = Matrix3::gramSchmidtModified(A, oM);
    Matrix3 q, r;
    Matrix3::householderQR(A, q, r, oH);
    double eC = Matrix3::orthogonalityError(qC);
    double eM = Matrix3::orthogonalityError(qM);
    double eH = Matrix3::orthogonalityError(q);
    EXPECT_GT(eC, eM);
    EXPECT_GT(eM, eH * 1000.0);
    EXPECT_LT(eH, 1e-14);
    std::cout << "D13 three ways: cgs = " << eC << "  mgs = " << eM
        << "  householder = " << eH
        << "  cgs/h = " << eC / eH << "  mgs/h = " << eM / eH << std::endl;
}

// 第四题：eps 从 1e-3 扫到 1e-7，看谁随 eps 涨、谁不涨；再用 Day04 的老矩阵交叉对照。
TEST(Day13Householder, SweepEpsKeepsHouseholderFlat) {
    const double epsList[5] = { 1e-3, 1e-4, 1e-5, 1e-6, 1e-7 };
    for (int n = 0; n < 5; ++n) {
        Matrix3 A = d12::threeDirections(epsList[n]);
        long long oC = 0, oM = 0, oH = 0;
        Matrix3 qC = Matrix3::gramSchmidtClassical(A, oC);
        Matrix3 qM = Matrix3::gramSchmidtModified(A, oM);
        Matrix3 q, r;
        Matrix3::householderQR(A, q, r, oH);
        double eC = Matrix3::orthogonalityError(qC);
        double eM = Matrix3::orthogonalityError(qM);
        double eH = Matrix3::orthogonalityError(q);
        EXPECT_LT(eH, 1e-13);
        EXPECT_GT(eC, eH);
        std::cout << "D13 sweep: eps = " << epsList[n] << "  cgs = " << eC
            << "  mgs = " << eM << "  householder = " << eH << std::endl;
    }
    // 换一族病态矩阵再跑一遍：结论不是挑例子挑出来的。
    Matrix3 A4 = Matrix3::nearlySingular(1e-5);
    long long o4c = 0, o4m = 0, o4h = 0;
    Matrix3 q4c = Matrix3::gramSchmidtClassical(A4, o4c);
    Matrix3 q4m = Matrix3::gramSchmidtModified(A4, o4m);
    Matrix3 q4, r4;
    Matrix3::householderQR(A4, q4, r4, o4h);
    double e4h = Matrix3::orthogonalityError(q4);
    EXPECT_LT(e4h, 1e-14);
    EXPECT_GT(Matrix3::orthogonalityError(q4m), e4h * 1000.0);
    std::cout << "D13 day04: cgs = " << Matrix3::orthogonalityError(q4c)
        << "  mgs = " << Matrix3::orthogonalityError(q4m)
        << "  householder = " << e4h << std::endl;
}

// 第五题：翻过去的方向和手算的精确正交基是不是同一组（允许整行反号）。
TEST(Day13Householder, BasisMatchesExactDirections) {
    Matrix3 A = d12::threeDirections(1e-5);
    Matrix3 exact = d12::exactBasis();
    long long oM = 0, oH = 0;
    Matrix3 qM = Matrix3::gramSchmidtModified(A, oM);
    Matrix3 q, r;
    Matrix3::householderQR(A, q, r, oH);
    double eM = d13::basisErrorAllowSign(qM, exact);
    double eH = d13::basisErrorAllowSign(q, exact);
    EXPECT_LT(eH, 1e-9);
    EXPECT_LT(eH, eM);
    EXPECT_LT(Matrix3::orthogonalityError(q), 1e-14);
    std::cout << "D13 basis: mgs = " << eM << "  householder = " << eH << std::endl;
}




namespace d14 {

    // 主例子：对角 5、其余负 2，也就是 7 乘单位阵减去 2 乘全 1 阵。
    Matrix3 mainMatrix() {
        double t[3][3] = { { 5.0, -2.0, -2.0 },{ -2.0, 5.0, -2.0 },{ -2.0, -2.0, 5.0 } };
        return Matrix3(t);
    }

    // 手算的真解，当独立尺子：三个分量都不是 0 也不是 1。
    Vector3 handAnswer() {
        return Vector3(2.0, 3.0, 4.0);
    }

    // 右端用现成的矩阵乘向量造出来，不另写一套乘法。
    Vector3 rightHand(const Matrix3& a) {
        return a * handAnswer();
    }

    // 故意猜错的起点，同样避开 0 和 1，方便逐笔审计乘除次数。
    Vector3 initialGuess() {
        return Vector3(3.0, 2.0, 2.0);
    }

    // 第 10 天被 Cholesky 挡住的不定矩阵，今天当「不保证越算越近」的反例。
    Matrix3 badMatrix() {
        double t[3][3] = { { 1.0, 2.0, 2.0 },{ 2.0, 1.0, 2.0 },{ 2.0, 2.0, 1.0 } };
        return Matrix3(t);
    }

    // 残差：右端减去 A 乘当前解，取三个分量里绝对值最大的那个。
    double residualInf(const Matrix3& a, const Vector3& b, const Vector3& x) {
        Vector3 r = b - a * x;
        double e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        return e;
    }

    // 两个向量逐分量差得最多是多少。
    double maxDiff(const Vector3& got, const Vector3& exact) {
        double e = std::fabs(got.x - exact.x);
        if (std::fabs(got.y - exact.y) > e) e = std::fabs(got.y - exact.y);
        if (std::fabs(got.z - exact.z) > e) e = std::fabs(got.z - exact.z);
        return e;
    }

} // namespace d14// 第一题：先判断会不会越算越近；反例必须三种都报出，且交回清零的解。
TEST(Day14Iterative, ContractionPredictsConvergence) {
    Matrix3 A = d14::mainMatrix();
    Matrix3 bad = d14::badMatrix();
    EXPECT_NEAR(Matrix3::jacobiContraction(A), 0.8, 1e-15);
    EXPECT_GE(Matrix3::jacobiContraction(bad), 1.0);
    Vector3 b = d14::rightHand(A);
    Vector3 g = d14::initialGuess();
    Vector3 x;
    long long oJ = 0, oG = 0, oS = 0;
    EXPECT_EQ(Matrix3::solveByJacobi(bad, b, g, x, 1e-10, 200, oJ), -1);
    EXPECT_LT(d14::maxDiff(x, Vector3(0.0, 0.0, 0.0)), 1e-15);
    EXPECT_EQ(oJ, 0);
    EXPECT_EQ(Matrix3::solveByGaussSeidel(bad, b, g, x, 1e-10, 200, oG), -1);
    EXPECT_EQ(oG, 0);
    EXPECT_EQ(Matrix3::solveBySOR(bad, b, g, x, 1.25, 1e-10, 200, oS), -1);
    EXPECT_EQ(oS, 0);
    std::cout << "D14 contraction: good = " << Matrix3::jacobiContraction(A)
        << "   bad = " << Matrix3::jacobiContraction(bad) << std::endl;
}

// 第二题：三种写法都得停在手算的真解附近，残差也确实小于容差。
TEST(Day14Iterative, ThreeMethodsReachHandAnswer) {
    Matrix3 A = d14::mainMatrix();
    Vector3 b = d14::rightHand(A);
    Vector3 g = d14::initialGuess();
    Vector3 exact = d14::handAnswer();
    Vector3 x;
    long long oJ = 0, oG = 0, oS = 0;
    int rJ = Matrix3::solveByJacobi(A, b, g, x, 1e-10, 200, oJ);
    EXPECT_GT(rJ, 0);
    EXPECT_LT(d14::maxDiff(x, exact), 1e-8);
    int rG = Matrix3::solveByGaussSeidel(A, b, g, x, 1e-10, 200, oG);
    EXPECT_GT(rG, 0);
    EXPECT_LT(d14::maxDiff(x, exact), 1e-8);
    int rS = Matrix3::solveBySOR(A, b, g, x, 1.25, 1e-10, 200, oS);
    EXPECT_GT(rS, 0);
    EXPECT_LT(d14::maxDiff(x, exact), 1e-8);
    EXPECT_LT(d14::residualInf(A, b, x), 1e-10);
    std::cout << "D14 answer: " << x.x << " " << x.y << " " << x.z << std::endl;
}

// 第三题：把轮数和乘除次数摆在同一行，三种方法一代比一代省。
TEST(Day14Iterative, RoundsAndOpsDropInOrder) {
    Matrix3 A = d14::mainMatrix();
    Vector3 b = d14::rightHand(A);
    Vector3 g = d14::initialGuess();
    Vector3 x;
    long long oJ = 0, oG = 0, oS = 0;
    int rJ = Matrix3::solveByJacobi(A, b, g, x, 1e-10, 200, oJ);
    int rG = Matrix3::solveByGaussSeidel(A, b, g, x, 1e-10, 200, oG);
    int rS = Matrix3::solveBySOR(A, b, g, x, 1.25, 1e-10, 200, oS);
    EXPECT_EQ(rJ, 102);
    EXPECT_EQ(rG, 56);
    EXPECT_EQ(rS, 26);
    EXPECT_EQ(oJ, 918);
    EXPECT_EQ(oG, 504);
    EXPECT_EQ(oS, 312);
    EXPECT_EQ(oJ, (long long)rJ * 9);
    EXPECT_EQ(oG, (long long)rG * 9);
    EXPECT_EQ(oS, (long long)rS * 12);
    std::cout << "D14 rounds/ops: jacobi " << rJ << "/" << oJ
        << "   gs " << rG << "/" << oG
        << "   sor " << rS << "/" << oS << std::endl;
}

// 第四题：扫八个松弛因子，看轮数先降后升；等于 2 必须报出。
TEST(Day14Iterative, SweepOmegaFindsBest) {
    Matrix3 A = d14::mainMatrix();
    Vector3 b = d14::rightHand(A);
    Vector3 g = d14::initialGuess();
    Vector3 x;
    long long ops = 0;
    double w[8] = { 1.00, 1.10, 1.20, 1.25, 1.30, 1.50, 1.80, 2.00 };
    int r[8];
    for (int i = 0; i < 8; ++i) {
        r[i] = Matrix3::solveBySOR(A, b, g, x, w[i], 1e-10, 200, ops);
        std::cout << "D14 omega " << w[i] << " -> " << r[i] << std::endl;
    }
    EXPECT_EQ(r[0], 56);
    EXPECT_EQ(r[3], 26);
    EXPECT_EQ(r[7], -1);
    for (int i = 1; i < 3; ++i) EXPECT_GT(r[i], r[i + 1]);
    EXPECT_GT(r[0], r[3]);
    EXPECT_GT(r[6], r[3]);
}

// 第五题：拿第 9 天的 LU 和第 10 天的 Cholesky 当独立尺子，解同一个方程组要对得上。
TEST(Day14Iterative, AgreesWithDirectSolvers) {
    Matrix3 A = d14::mainMatrix();
    Vector3 b = d14::rightHand(A);
    Vector3 g = d14::initialGuess();
    Vector3 exact = d14::handAnswer();
    Vector3 x;
    long long oI = 0, oL = 0, oC = 0;
    Matrix3::solveBySOR(A, b, g, x, 1.25, 1e-10, 200, oI);
    Matrix3 L, U;
    Matrix3::luDecompose(A, L, U, oL);
    Vector3 byLU = Matrix3::solveByLU(L, U, b, oL);
    Matrix3 lc;
    EXPECT_TRUE(Matrix3::choleskyDecompose(A, lc, oC));
    Vector3 byChol = Matrix3::solveByCholesky(lc, b, oC);
    EXPECT_LT(d14::maxDiff(byLU, exact), 1e-12);
    EXPECT_LT(d14::maxDiff(byChol, exact), 1e-12);
    EXPECT_LT(d14::maxDiff(x, byLU), 1e-8);
    std::cout << "D14 cross: lu " << byLU.x << "  chol " << byChol.x
        << "  iterative " << x.x << std::endl;
}

// 第六题：第二周收口，六天各取一个能用手算核实的数字，一条命令全打出来。
TEST(Day14Recap, SecondWeekOneCommand) {
    std::cout << "day   what                          got              expected" << std::endl;
    double eps = 1e-14;
    Matrix3 A8 = Matrix3::smallPivotMatrix(eps);
    Vector3 b8 = Vector3(5.0 + eps, 6.0, 9.0);
    double eN = d14::maxDiff(Matrix3::gaussNoPivot(A8, b8), Vector3(1.0, 2.0, 3.0)) / 3.0;
    double eP = d14::maxDiff(Matrix3::gaussPartialPivot(A8, b8), Vector3(1.0, 2.0, 3.0)) / 3.0;
    EXPECT_GT(eN, 1e-3);
    EXPECT_LT(eP, 1e-9);
    std::cout << "D08   pivot / no pivot error       " << eP << " / " << eN << "        1e-9 / 1e-3" << std::endl;
    double t9[3][3] = { { 2.0, 1.0, 1.0 },{ 4.0, 5.0, 4.0 },{ 6.0, 6.0, 9.0 } };
    double t10[3][3] = { { 4.0, 6.0, 4.0 },{ 6.0, 18.0, 18.0 },{ 4.0, 18.0, 24.0 } };
    double t11[3][3] = { { 4.0, 8.0, 12.0 },{ 8.0, 13.0, 12.0 },{ 12.0, 12.0, -7.0 } };
    double d9 = Matrix3(t9).determinant();
    double d10 = Matrix3(t10).determinant();
    double d11 = Matrix3(t11).determinant();
    EXPECT_NEAR(d9, 24.0, 1e-9);
    EXPECT_NEAR(d10, 144.0, 1e-9);
    EXPECT_NEAR(d11, -60.0, 1e-9);
    std::cout << "D09   det of LU example            " << d9 << "              24" << std::endl;
    std::cout << "D10   det of Cholesky example      " << d10 << "             144" << std::endl;
    std::cout << "D11   det of LDL example           " << d11 << "             -60" << std::endl;
    Matrix3 A12 = d12::threeDirections(1e-5);
    long long o12 = 0, o13 = 0;
    double eC = Matrix3::orthogonalityError(Matrix3::gramSchmidtClassical(A12, o12));
    double eM = Matrix3::orthogonalityError(Matrix3::gramSchmidtModified(A12, o12));
    EXPECT_GT(eC, 1e-5);
    EXPECT_LT(eM, 1e-9);
    std::cout << "D12   classical / modified         " << eC << " / " << eM << "    1e-5 / 1e-9" << std::endl;
    Matrix3 q, r;
    Matrix3::householderQR(A12, q, r, o13);
    double eH = Matrix3::orthogonalityError(q);
    EXPECT_LT(eH, 1e-14);
    EXPECT_EQ(o13, 31);
    std::cout << "D13   householder / ops            " << eH << " / " << o13 << "    1e-14 / 31" << std::endl;
}