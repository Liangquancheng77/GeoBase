#include "../include/GeoBase/Matrix3.h"
#include "../include/GeoBase/Matrix4.h"   // 需要 Matrix4 定义
#include <cmath>
#include <cstring>

// ----- 构造与单位矩阵 -----
Matrix3::Matrix3() {
    setIdentity();
}

Matrix3::Matrix3(double val) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            m[i][j] = val;
}

Matrix3::Matrix3(const double arr[3][3]) {
    memcpy(m, arr, sizeof(double) * 9);
}

Matrix3 Matrix3::identity() {
    Matrix3 res;
    res.setIdentity();
    return res;
}

void Matrix3::setIdentity() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            m[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }
}

// ----- 三轴旋转矩阵 -----
Matrix3 Matrix3::rotationX(double rad) {
    double c = std::cos(rad), s = std::sin(rad);
    Matrix3 res;
    res.m[0][0] = 1.0; res.m[0][1] = 0.0; res.m[0][2] = 0.0;
    res.m[1][0] = 0.0; res.m[1][1] = c;   res.m[1][2] = -s;
    res.m[2][0] = 0.0; res.m[2][1] = s;   res.m[2][2] = c;
    return res;
}

void Matrix3::setRotationX(double rad) {
    *this = rotationX(rad);
}

Matrix3 Matrix3::rotationY(double rad) {
    double c = std::cos(rad), s = std::sin(rad);
    Matrix3 res;
    res.m[0][0] = c;   res.m[0][1] = 0.0; res.m[0][2] = s;
    res.m[1][0] = 0.0; res.m[1][1] = 1.0; res.m[1][2] = 0.0;
    res.m[2][0] = -s;  res.m[2][1] = 0.0; res.m[2][2] = c;
    return res;
}

void Matrix3::setRotationY(double rad) {
    *this = rotationY(rad);
}

Matrix3 Matrix3::rotationZ(double rad) {
    double c = std::cos(rad), s = std::sin(rad);
    Matrix3 res;
    res.m[0][0] = c;   res.m[0][1] = -s;  res.m[0][2] = 0.0;
    res.m[1][0] = s;   res.m[1][1] = c;   res.m[1][2] = 0.0;
    res.m[2][0] = 0.0; res.m[2][1] = 0.0; res.m[2][2] = 1.0;
    return res;
}

void Matrix3::setRotationZ(double rad) {
    *this = rotationZ(rad);
}

// ----- 运算 -----
Matrix3 Matrix3::operator*(const Matrix3& other) const {
    Matrix3 res;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            res.m[i][j] = m[i][0] * other.m[0][j] +
                m[i][1] * other.m[1][j] +
                m[i][2] * other.m[2][j];
        }
    }
    return res;
}

Vector3 Matrix3::operator*(const Vector3& v) const {
    return Vector3(
        m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
        m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
    );
}

// 转置
Matrix3 Matrix3::transpose() const {
    Matrix3 res;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            res.m[i][j] = m[j][i];
    return res;
}

// ----- 与 Matrix4 互转 -----
Matrix4 Matrix3::toMatrix4() const {
    Matrix4 result;
    // 先将结果设为单位矩阵（第四行[0,0,0,1]）
    result.setIdentity();
    // 复制左上角 3x3
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            result.m[i][j] = m[i][j];
    return result;
}

void Matrix3::fromMatrix4(const Matrix4& mat4) {
    // 提取左上角 3x3
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            m[i][j] = mat4.m[i][j];
}

// ----- 工具 -----
bool Matrix3::isApprox(const Matrix3& other, double eps) const {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (std::fabs(m[i][j] - other.m[i][j]) > eps)
                return false;
    return true;
}

// 求行列式
double Matrix3::determinant() const {
    // 按第一行展开
    long double a = m[0][0], b = m[0][1], c = m[0][2];
    long double d = m[1][0], e = m[1][1], f = m[1][2];
    long double g = m[2][0], h = m[2][1], i = m[2][2];
    long double a1 = a * (e * i - f * h);
    long double a2 = -b * (d * i - f * g);
    long double a3 = c * (d * h - e * g);
    long double det1 = a1+a2;
    long double det = det1 +a3;
    //long double det = a * (e * i - f * h)
    //    - b * (d * i - f * g)
    //    + c * (d * h - e * g);
    return static_cast<double>(det);
}

// 求逆
Matrix3 Matrix3::inverse() const {
    double det = determinant();
    // 假设 det != 0，实际使用时请检查
    double invDet = 1.0 / det;
    // 计算伴随矩阵（余子式矩阵的转置）
    double a = m[0][0], b = m[0][1], c = m[0][2];
    double d = m[1][0], e = m[1][1], f = m[1][2];
    double g = m[2][0], h = m[2][1], i = m[2][2];

    Matrix3 adj;
    adj.m[0][0] = (e * i - f * h);
    adj.m[0][1] = -(d * i - f * g);
    adj.m[0][2] = (d * h - e * g);
    adj.m[1][0] = -(b * i - c * h);
    adj.m[1][1] = (a * i - c * g);
    adj.m[1][2] = -(a * h - b * g);
    adj.m[2][0] = (b * f - c * e);
    adj.m[2][1] = -(a * f - c * d);
    adj.m[2][2] = (a * e - b * d);

    // 乘以 1/det 得到逆矩阵
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            adj.m[i][j] *= invDet;
    return adj;
}


// 新增：病态方程组、行和范数、放大上界 =====// 造一个三行几乎一样的矩阵：eps 越小，这个方程组越难算准。
Matrix3 Matrix3::nearlySingular(double eps) {
    Matrix3 a;
    a.m[0][0] = 1.0; a.m[0][1] = 1.0;       a.m[0][2] = 1.0;
    a.m[1][0] = 1.0; a.m[1][1] = 1.0 + eps; a.m[1][2] = 1.0;
    a.m[2][0] = 1.0; a.m[2][1] = 1.0;       a.m[2][2] = 1.0 + eps;
    return a;
}

// 量一个矩阵「一行加起来最多有多大」：每行取绝对值相加，返回最大的那行。
double Matrix3::rowSumNorm(const Matrix3& a) {
    double best = 0.0;
    for (int i = 0; i < 3; ++i) {
        double sum = 0.0;
        for (int j = 0; j < 3; ++j) sum += std::fabs(a.m[i][j]);
        if (sum > best) best = sum;
    }
    return best;
}

// 事先算出「右端差一点点，解最多差多少倍」：矩阵大小乘上它逆矩阵的大小。
double Matrix3::conditionNumberByRowSum(const Matrix3& a) {
    return rowSumNorm(a) * rowSumNorm(a.inverse());
}

// 用项目里现成的求逆解方程组 A*x=b：解就是 A 的逆乘右端。
Vector3 Matrix3::solveByInverse(const Matrix3& a, const Vector3& b) {
    return a.inverse() * b;
}


// 欧拉角转正交矩阵
Matrix3 Matrix3::fromEulerAngles(const EulerAngles angles) {

    Matrix3 my = Matrix3::rotationY(angles.yaw);
    Matrix3 mx = Matrix3::rotationX(angles.pitch);
    Matrix3 mz = Matrix3::rotationZ(angles.roll);

    return mz * mx * my;

}


// 正交矩阵转欧拉角
//EulerAngles Matrix3::toEulerAngles() const {
//
//    double r11 = m[0][0], r12 = m[0][1], r13 = m[0][2];
//    double r21 = m[1][0], r22 = m[1][1]; 
//    double r31 = m[2][0], r32 = m[2][1], r33 = m[2][2];
//
//    //double pitch = atan2(-r31,sqrt(r11*r11+r21*r21));
//
//    // 鲁棒性：防止浮点误差导致根号内为负数
//    double sqrtVal = r11 * r11 + r21 * r21;
//    sqrtVal = std::fmax(sqrtVal, 0.0);
//    double pitch = atan2(-r31, std::sqrt(sqrtVal));
//
//    EulerAngles angles;
//    angles.pitch = pitch;
//    
//    if (std::abs(std::abs(pitch)-(PI/2.0)) > EPS_ABS) {
//        //非万向锁
//        double r32 = m[2][1];
//        double r33 = m[2][2];
//        double yaw = atan2(r21, r11);
//        double roll = atan2(r32, r33);
//        angles.yaw = yaw;
//        angles.roll = roll;
//    }
//    else {
//        //万向锁,令其中之一等于0
//        double yaw = 0.0;
//        double roll;
//        if (pitch > 0.0) {
//            roll = atan2(m[0][1], m[0][2]);
//        }
//        else {
//            roll = atan2(-m[0][1], -m[0][2]);
//        }
//        angles.yaw = yaw;
//        angles.roll = roll;
//    }
//
//    // 角度归一化
//    if (angles.yaw > PI) angles.yaw -= 2 * PI;
//    if (angles.yaw < -PI) angles.yaw += 2 * PI;
//    if (angles.roll > PI) angles.roll -= 2 * PI;
//    if (angles.roll < -PI) angles.roll += 2 * PI;
//
//    return angles;
//
//
//}

EulerAngles Matrix3::toEulerAngles() const {
    double r11 = m[0][0], r12 = m[0][1], r13 = m[0][2];
    double r21 = m[1][0], r22 = m[1][1]; // r21, r23 未使用
    double r31 = m[2][0], r32 = m[2][1], r33 = m[2][2];

    // pitch = β ∈ [-π/2, π/2]
    double cosPitch = std::sqrt(r31 * r31 + r33 * r33);
    double pitch = std::atan2(r32, cosPitch);

    EulerAngles angles;
    angles.pitch = pitch;

    const double EPS = 1e-12;
    if (std::abs(cosPitch) > EPS) {   // 等价于 cosβ ≠ 0
        double yaw = std::atan2(-r31, r33);   // α
        double roll = std::atan2(-r12, r22);   // γ
        angles.yaw = yaw;
        angles.roll = roll;
    }
    else {
        // 万向锁：强制 roll = 0，求 yaw
        double yaw = std::atan2(r13, r11);
        angles.yaw = yaw;
        angles.roll = 0.0;
    }

    // 如需归一化到 (-π, π]，可保留原有代码（实际 atan2 已满足）
    return angles;
}

// 是否是正交矩阵
bool Matrix3::isOrthogonal() const {
    //Matrix3 trans = transpose();
    //Matrix3 result = trans * *this;
    //for (size_t i = 0; i < 3; i++)
    //{
    //    for (size_t j = 0; j < 3; j++)
    //    {
    //        if (i==j)
    //        {
    //            if (std::abs(result.m[i][j] - 1.0) > EPS_ABS)
    //            {
    //                return false;
    //            }
    //        }
    //        else
    //        {
    //            if (std::abs(result.m[i][j]) > EPS_ABS)
    //            {
    //                return false;
    //            }
    //        }
    //    }
    //}

    for (size_t i = 0; i < 3; i++)
    {
        double len = m[i][0] * m[i][0] + m[i][1] * m[i][1] + m[i][2] * m[i][2];
        if (std::abs(len - 1.0) > EPS_ABS) {
            return false;
        }
        // 验证行向量的正交性
        for (size_t j = i + 1; j < 3; j++)
        {
            if (std::abs(m[i][0] * m[j][0] + m[i][1] * m[j][1] + m[i][2] * m[j][2]) > EPS_ABS) {
                return false;
            }
        }
    }

    return true;
}


// 造一个第一列第一个数特别小的矩阵：eps 越小，不选主元的消元越容易出错。
Matrix3 Matrix3::smallPivotMatrix(double eps) {
    Matrix3 a;
    a.m[0][0] = eps;  a.m[0][1] = 1.0;  a.m[0][2] = 1.0;
    a.m[1][0] = 1.0;  a.m[1][1] = 1.0;  a.m[1][2] = 1.0;
    a.m[2][0] = 1.0;  a.m[2][1] = 1.0;  a.m[2][2] = 2.0;
    return a;
}

// 不选主元的高斯消元：直接拿对角线上那个数当除数，不换行。
Vector3 Matrix3::gaussNoPivot(const Matrix3& a, const Vector3& b) {
    double M[3][4];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) M[i][j] = a.m[i][j];
    }
    M[0][3] = b.x;  M[1][3] = b.y;  M[2][3] = b.z;

    // 逐列消元：第 k 步用第 k 行把下面各行的第 k 列消成 0。
    for (int k = 0; k < 3; ++k) {
        double pivot = M[k][k];
        for (int i = k + 1; i < 3; ++i) {
            double factor = M[i][k] / pivot;
            M[i][k] = 0.0;
            for (int j = k + 1; j < 3; ++j)
                M[i][j] = M[i][j] - factor * M[k][j];
            M[i][3] = M[i][3] - factor * M[k][3];
        }
    }

    // 回代：从最后一行往上，逐个解出 x2、x1、x0。
    double x[3] = { 0.0, 0.0, 0.0 };
    for (int i = 2; i >= 0; --i) {
        double s = M[i][3];
        for (int j = i + 1; j < 3; ++j) s = s - M[i][j] * x[j];
        x[i] = s / M[i][i];
    }
    return Vector3(x[0], x[1], x[2]);
}

// 部分选主元的高斯消元：每步先在当前列往下找绝对值最大的那行换上来。
Vector3 Matrix3::gaussPartialPivot(const Matrix3& a, const Vector3& b) {
    double M[3][4];
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) M[i][j] = a.m[i][j];
    }
    M[0][3] = b.x;  M[1][3] = b.y;  M[2][3] = b.z;

    // 逐列消元：消之前先挑主元行，整行交换（右端那一列跟着换）。
    for (int k = 0; k < 3; ++k) {
        int best = k;
        for (int i = k + 1; i < 3; ++i)
            if (std::fabs(M[i][k]) > std::fabs(M[best][k])) best = i;
        if (best != k) {
            for (int j = 0; j < 4; ++j) {
                double t = M[k][j];  M[k][j] = M[best][j];  M[best][j] = t;
            }
        }
        double pivot = M[k][k];
        for (int i = k + 1; i < 3; ++i) {
            double factor = M[i][k] / pivot;
            M[i][k] = 0.0;
            for (int j = k + 1; j < 3; ++j)
                M[i][j] = M[i][j] - factor * M[k][j];
            M[i][3] = M[i][3] - factor * M[k][3];
        }
    }

    // 回代：和上面那个写法逐行相同。
    double x[3] = { 0.0, 0.0, 0.0 };
    for (int i = 2; i >= 0; --i) {
        double s = M[i][3];
        for (int j = i + 1; j < 3; ++j) s = s - M[i][j] * x[j];
        x[i] = s / M[i][i];
    }
    return Vector3(x[0], x[1], x[2]);
}


// 把矩阵拆成 L（对角全是 1 的下三角）和 U（上三角），使 a = L*U；ops 累计这次用了多少次乘除。
void Matrix3::luDecompose(const Matrix3& a, Matrix3& L, Matrix3& U, long long& ops) {
    L.setIdentity();
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) U.m[i][j] = 0.0;

    // 逐列推进：第 k 步先算 U 的第 k 行，再算 L 的第 k 列。
    for (int k = 0; k < 3; ++k) {
        for (int j = k; j < 3; ++j) {
            double s = a.m[k][j];
            for (int m = 0; m < k; ++m) {
                s = s - L.m[k][m] * U.m[m][j];
                ++ops;
            }
            U.m[k][j] = s;
        }
        for (int i = k + 1; i < 3; ++i) {
            double s = a.m[i][k];
            for (int m = 0; m < k; ++m) {
                s = s - L.m[i][m] * U.m[m][k];
                ++ops;
            }
            L.m[i][k] = s / U.m[k][k];
            ++ops;
        }
    }
}

// 顺着解 L*y = b：L 是下三角，从上往下逐个把 y 算出来；ops 累计乘除次数。
Vector3 Matrix3::forwardSubstitute(const Matrix3& L, const Vector3& b, long long& ops) {
    double rhs[3] = { b.x, b.y, b.z };
    double y[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < 3; ++i) {
        double s = rhs[i];
        for (int j = 0; j < i; ++j) {
            s = s - L.m[i][j] * y[j];
            ++ops;
        }
        y[i] = s / L.m[i][i];
        ++ops;
    }
    return Vector3(y[0], y[1], y[2]);
}

// 倒着解 U*x = y：U 是上三角，从下往上逐个把 x 算出来；ops 累计乘除次数。
Vector3 Matrix3::backSubstitute(const Matrix3& U, const Vector3& y, long long& ops) {
    double rhs[3] = { y.x, y.y, y.z };
    double x[3] = { 0.0, 0.0, 0.0 };
    for (int i = 2; i >= 0; --i) {
        double s = rhs[i];
        for (int j = i + 1; j < 3; ++j) {
            s = s - U.m[i][j] * x[j];
            ++ops;
        }
        x[i] = s / U.m[i][i];
        ++ops;
    }
    return Vector3(x[0], x[1], x[2]);
}

// 用拆好的 L、U 解一个右端：先顺着解再倒着解；分解只需做一次，ops 累计本次求解的乘除。
Vector3 Matrix3::solveByLU(const Matrix3& L, const Matrix3& U, const Vector3& b, long long& ops) {
    Vector3 y = forwardSubstitute(L, b, ops);
    return backSubstitute(U, y, ops);
}


// 判断矩阵对不对称：主对角线两边对应位置都相等才算对称。
bool Matrix3::isSymmetric(const Matrix3& a, double eps) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < i; ++j)
            if (std::fabs(a.m[i][j] - a.m[j][i]) > eps) return false;
    return true;
}

// 用三个顺序主子式判断正定：三块行列式全大于零才算好脾气。
bool Matrix3::isPositiveDefiniteByMinors(const Matrix3& a) {
    double d1 = a.m[0][0];
    double d2 = a.m[0][0] * a.m[1][1] - a.m[0][1] * a.m[1][0];
    double d3 = a.determinant();
    return d1 > 0.0 && d2 > 0.0 && d3 > 0.0;
}

// 开方分解：把对称正定矩阵拆成 a = L * L 的转置；不够格返回 false 并把 L 清零，ops 累计乘除。
bool Matrix3::choleskyDecompose(const Matrix3& a, Matrix3& L, long long& ops) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) L.m[i][j] = 0.0;

    // 第一道：不对称就不是这类好脾气的矩阵，直接挡住，一次乘除都不做。
    if (!isSymmetric(a, 1e-12)) return false;

    // 逐列推进：第 j 步先算要开方的数，开方得对角，再算这一列下面的数。
    for (int j = 0; j < 3; ++j) {
        double d = a.m[j][j];
        for (int m = 0; m < j; ++m) {
            d = d - L.m[j][m] * L.m[j][m];
            ++ops;
        }
        // 第二道：开方参数不大于零说明不正定，挡在开方之前，不硬算出非数。
        if (d <= 0.0) {
            for (int i = 0; i < 3; ++i)
                for (int k = 0; k < 3; ++k) L.m[i][k] = 0.0;
            return false;
        }
        L.m[j][j] = std::sqrt(d);
        for (int i = j + 1; i < 3; ++i) {
            double s = a.m[i][j];
            for (int m = 0; m < j; ++m) {
                s = s - L.m[i][m] * L.m[j][m];
                ++ops;
            }
            L.m[i][j] = s / L.m[j][j];
            ++ops;
        }
    }
    return true;
}

// 用拆好的 L 解一个右端：先顺着解 L*y=b，再把 L 转置当上三角倒着解，ops 累计乘除。
Vector3 Matrix3::solveByCholesky(const Matrix3& L, const Vector3& b, long long& ops) {
    Vector3 y = forwardSubstitute(L, b, ops);
    Matrix3 Lt = L.transpose();
    return backSubstitute(Lt, y, ops);
}


// 不开方分解：把对称矩阵拆成 a = L * D * L 的转置，L 对角全为 1，D 是对角数组；算不动返回 false 并把 L 与 d 清零，ops 累计乘除。
bool Matrix3::ldlDecompose(const Matrix3& a, Matrix3& L, double d[3], long long& ops) {
    // 先把 L 和 d 全清零；失败时也交回一份干净结果，不留下半截矩阵。
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) L.m[i][j] = 0.0;
        d[i] = 0.0;
    }

    // 第一道：不对称就不可能是 L D L 的转置，直接挡住，一次乘除都不做。
    if (!isSymmetric(a, 1e-12)) return false;

    // 过了对称这关才把 L 的对角设成 1：Doolittle 式单位下三角，是分解的定义，不是初始状态。
    for (int i = 0; i < 3; ++i) L.m[i][i] = 1.0;

    // 逐列推进：第 k 步先算 d[k]，再用 d[k] 当除数算 L 的第 k 列。
    for (int k = 0; k < 3; ++k) {
        double s = a.m[k][k];
        for (int m = 0; m < k; ++m) {
            double t = L.m[k][m] * d[m];
            ++ops;
            s = s - t * L.m[k][m];
            ++ops;
        }
        d[k] = s;

        // 第二道：d 为零且后面还要拿它做除数，就明确报算不动，不硬除出非数。
        if (std::fabs(d[k]) <= 1e-12 && k < 2) {
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) L.m[i][j] = 0.0;
                d[i] = 0.0;
            }
            return false;
        }

        for (int i = k + 1; i < 3; ++i) {
            double u = a.m[i][k];
            for (int m = 0; m < k; ++m) {
                double t = L.m[i][m] * d[m];
                ++ops;
                u = u - t * L.m[k][m];
                ++ops;
            }
            L.m[i][k] = u / d[k];
            ++ops;
        }
    }
    return true;
}

// 用拆好的 L 和 D 解一个右端：先解 L*y=b，再解 D*z=y，最后解 L 转置*x=z；D 里有零就明确返回 false 并把 x 清零。
bool Matrix3::solveByLDL(const Matrix3& L, const double d[3], const Vector3& b, Vector3& x, long long& ops) {
    x = Vector3(0.0, 0.0, 0.0);

    // 第三道：D 的对角有零，解 D*z=y 要除零，明确报出，不算出非数；ops 一次都没加。
    for (int i = 0; i < 3; ++i)
        if (std::fabs(d[i]) <= 1e-12) return false;

    double y[3] = { b.x, b.y, b.z };
    // L 的对角全是 1，顺着解时不用除；每减一项记一次乘。
    for (int i = 0; i < 3; ++i) {
        double s = y[i];
        for (int j = 0; j < i; ++j) {
            s = s - L.m[i][j] * y[j];
            ++ops;
        }
        y[i] = s;
    }

    // 只有这一步要除：D 的对角 4、负 3、5 都不是 1，三笔都是真需要的。
    double z[3];
    for (int i = 0; i < 3; ++i) {
        z[i] = y[i] / d[i];
        ++ops;
    }

    // L 的转置对角也是 1，倒着解时同样不用除。
    double r[3] = { 0.0, 0.0, 0.0 };
    for (int i = 2; i >= 0; --i) {
        double s = z[i];
        for (int j = i + 1; j < 3; ++j) {
            s = s - L.m[j][i] * r[j];
            ++ops;
        }
        r[i] = s;
    }
    x = Vector3(r[0], r[1], r[2]);
    return true;
}

// 数出 D 里负数和零的个数：负数个数是负惯性指数，零的个数说明矩阵秩亏多少。
void Matrix3::diagonalSigns(const double d[3], int& negative, int& zero) {
    negative = 0;
    zero = 0;
    for (int i = 0; i < 3; ++i) {
        if (d[i] < -1e-12) ++negative;
        if (std::fabs(d[i]) <= 1e-12) ++zero;
    }
}


// 经典掰法：投影系数全部用原始那一行算，算完再统一减掉；ops 累计乘除，开方另说。
Matrix3 Matrix3::gramSchmidtClassical(const Matrix3& a, long long& ops) {
    Matrix3 q;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) q.m[i][j] = 0.0;
    for (int j = 0; j < 3; ++j) {
        double w[3] = { a.m[j][0], a.m[j][1], a.m[j][2] };
        double r[3] = { 0.0, 0.0, 0.0 };
        // 先把这一行在每个已掰好方向上的投影系数一次算完，全用原始的 a.m[j]。
        for (int i = 0; i < j; ++i) {
            for (int k = 0; k < 3; ++k) {
                r[i] = r[i] + q.m[i][k] * a.m[j][k];
                ++ops;
            }
        }
        // 再按这些系数把已掰好的方向一一减掉。
        for (int i = 0; i < j; ++i) {
            for (int k = 0; k < 3; ++k) {
                w[k] = w[k] - r[i] * q.m[i][k];
                ++ops;
            }
        }
        // 归一化：先算长度平方，再开方，最后三个分量各除一次。
        double s = 0.0;
        for (int k = 0; k < 3; ++k) {
            s = s + w[k] * w[k];
            ++ops;
        }
        double len = std::sqrt(s);
        for (int k = 0; k < 3; ++k) {
            q.m[j][k] = w[k] / len;
            ++ops;
        }
    }
    return q;
}

// 修正掰法：每减一次就用刚减完的当前行重算投影系数；ops 累计乘除，开方另说。
Matrix3 Matrix3::gramSchmidtModified(const Matrix3& a, long long& ops) {
    Matrix3 q;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) q.m[i][j] = 0.0;
    for (int j = 0; j < 3; ++j) {
        double w[3] = { a.m[j][0], a.m[j][1], a.m[j][2] };
        // 逐个方向处理：每处理一个，投影系数都用此刻的 w 重算，减完再算下一个。
        for (int i = 0; i < j; ++i) {
            double r = 0.0;
            for (int k = 0; k < 3; ++k) {
                r = r + q.m[i][k] * w[k];
                ++ops;
            }
            for (int k = 0; k < 3; ++k) {
                w[k] = w[k] - r * q.m[i][k];
                ++ops;
            }
        }
        // 归一化与经典掰法完全一样：3 次乘、1 次开方、3 次除。
        double s = 0.0;
        for (int k = 0; k < 3; ++k) {
            s = s + w[k] * w[k];
            ++ops;
        }
        double len = std::sqrt(s);
        for (int k = 0; k < 3; ++k) {
            q.m[j][k] = w[k] / len;
            ++ops;
        }
    }
    return q;
}

// 量「还不够垂直」的程度：Q 乘 Q 的转置减单位阵，取绝对值最大的那一格。
double Matrix3::orthogonalityError(const Matrix3& q) {
    Matrix3 g = q * q.transpose();
    double e = 0.0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double t = g.m[i][j] - ((i == j) ? 1.0 : 0.0);
            if (std::fabs(t) > e) e = std::fabs(t);
        }
    }
    return e;
}




// 造一面镜面反射矩阵：H = I 减 beta 乘 v 乘 v 的转置；H 对称、正交、保持长度。
Matrix3 Matrix3::householderMirror(const Vector3& v, double beta) {
    double c[3] = { v.x, v.y, v.z };
    Matrix3 h;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            h.m[i][j] = ((i == j) ? 1.0 : 0.0) - beta * c[i] * c[j];
    return h;
}

// 量上三角下面还剩多少：理想是 0，用来确认该消掉的都消干净了。
double Matrix3::lowerTriangleResidual(const Matrix3& r) {
    double e = 0.0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < i; ++j)
            if (std::fabs(r.m[i][j]) > e) e = std::fabs(r.m[i][j]);
    return e;
}

// 用两面镜子把三行方向消成上三角：q 按行交回正交单位方向，r 是上三角，ops 累计消元里的乘除。
void Matrix3::householderQR(const Matrix3& a, Matrix3& q, Matrix3& r, long long& ops) {
    // 先把三行方向摆成三列：这样每一列是一个方向，方便逐列把对角线下面消成 0。
    Matrix3 w = a.transpose();
    // bigQ 从单位阵开始，每用一面镜子就右乘一次，最后它的列是正交单位方向。
    Matrix3 bigQ;
    // 3 阶只要两面镜子：第 0 列和第 1 列；最后一列下面本来就没有数。
    for (int k = 0; k < 2; ++k) {
        // 取第 k 列从第 k 行往下的那一段 x。
        double x[3] = { 0.0, 0.0, 0.0 };
        for (int i = k; i < 3; ++i) x[i] = w.m[i][k];
        // 算这一段长度的平方，再开方得到长度。
        double s = 0.0;
        for (int i = k; i < 3; ++i) {
            s = s + x[i] * x[i];
            ++ops;
        }
        double len = std::sqrt(s);
        // 取与 x[k] 反号的长度：v[k] 变成两个数相加，躲开相减抵消。
        double alpha = (x[k] > 0.0) ? -len : len;
        double v[3] = { 0.0, 0.0, 0.0 };
        for (int i = k; i < 3; ++i) v[i] = x[i];
        v[k] = x[k] - alpha;
        // 算 v 点乘 v，再定出镜子的系数 beta。
        double vv = 0.0;
        for (int i = k; i < 3; ++i) {
            vv = vv + v[i] * v[i];
            ++ops;
        }
        double beta = 2.0 / vv;
        ++ops;
        // 把镜子作用到 k 右边的每一列：先算点乘，再整列减掉。
        for (int j = k + 1; j < 3; ++j) {
            double dot = 0.0;
            for (int i = k; i < 3; ++i) {
                dot = dot + v[i] * w.m[i][j];
                ++ops;
            }
            double t = beta * dot;
            ++ops;
            for (int i = k; i < 3; ++i) {
                w.m[i][j] = w.m[i][j] - t * v[i];
                ++ops;
            }
        }
        // 第 k 列不用算：H 乘 x 等于 alpha 乘第 k 个单位向量，是镜面反射的定义，直接写结果。
        for (int i = k; i < 3; ++i)
            w.m[i][k] = (i == k) ? alpha : 0.0;
        // 用现成的矩阵乘法把这面镜子累积进 Q；这一步按 Day12 误差尺子的口径不逐笔计 ops。
        Vector3 vv3 = Vector3(v[0], v[1], v[2]);
        Matrix3 h = householderMirror(vv3, beta);
        bigQ = bigQ * h;
    }
    r = w;
    // Q 的列是正交方向；转置一次交回按行排列，和 Day12 的输出同形、能喂同一把尺子。
    q = bigQ.transpose();
}



// 量「会不会越算越近」：造出雅可比迭代矩阵，用第 4 天现成的行和范数量它；小于 1 才保证收敛。
double Matrix3::jacobiContraction(const Matrix3& a) {
    Matrix3 t;
    // 对角为零时没法当除数，交回一个大于 1 的数，让三个求解函数统一报出。
    for (int i = 0; i < 3; ++i) {
        if (a.m[i][i] == 0.0) return 2.0;
    }
    // 迭代矩阵：对角清零；其余格子是 负 a 的 i j 格 除以 a 的 i i 格。
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            t.m[i][j] = (i == j) ? 0.0 : -a.m[i][j] / a.m[i][i];
        }
    }
    // 复用第 4 天写好的 rowSumNorm，不另写一套量法。
    return rowSumNorm(t);
}

// 雅可比迭代：每轮整批用上一轮的旧值更新三个分量；返回轮数，负 1 表示不保证收敛或轮数用尽。
int Matrix3::solveByJacobi(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops) {
    // 先把输出与计数清零：下面任何一条不满足，都交回一份干净结果，不留下半截答案。
    x = Vector3(0.0, 0.0, 0.0);
    ops = 0;
    if (jacobiContraction(a) >= 1.0) return -1;
    double rhs[3] = { b.x, b.y, b.z };
    double cur[3] = { guess.x, guess.y, guess.z };
    for (int k = 1; k <= maxRounds; ++k) {
        double next[3] = { 0.0, 0.0, 0.0 };
        // 这一轮三个分量全用 cur（上一轮旧值），算完才统一换掉。
        for (int i = 0; i < 3; ++i) {
            double s = rhs[i];
            for (int j = 0; j < 3; ++j) {
                if (j == i) continue;
                s = s - a.m[i][j] * cur[j];
                ++ops;
            }
            next[i] = s / a.m[i][i];
            ++ops;
        }
        for (int i = 0; i < 3; ++i) cur[i] = next[i];
        // 残差是「够不够近」的尺子，用现成的矩阵乘向量算；按 Day12 的同一口径不逐笔计 ops。
        Vector3 v = Vector3(cur[0], cur[1], cur[2]);
        Vector3 r = b - a * v;
        double e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        if (e < tol) {
            x = v;
            return k;
        }
    }
    // 轮数用尽也算没算出来，交回清零的解，不把最后一轮的近似解冒充答案。
    return -1;
}

// 高斯-赛德尔迭代：一个分量刚算出来就立刻给本轮后面用；返回轮数。
int Matrix3::solveByGaussSeidel(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops) {
    // 先把输出与计数清零：任何一条不满足，都交回一份干净结果。
    x = Vector3(0.0, 0.0, 0.0);
    ops = 0;
    if (jacobiContraction(a) >= 1.0) return -1;
    double rhs[3] = { b.x, b.y, b.z };
    double cur[3] = { guess.x, guess.y, guess.z };
    for (int k = 1; k <= maxRounds; ++k) {
        // 直接原地更新 cur：算第 i 个分量时，前面 i 个已经是本轮新值。
        for (int i = 0; i < 3; ++i) {
            double s = rhs[i];
            for (int j = 0; j < 3; ++j) {
                if (j == i) continue;
                s = s - a.m[i][j] * cur[j];
                ++ops;
            }
            cur[i] = s / a.m[i][i];
            ++ops;
        }
        Vector3 v = Vector3(cur[0], cur[1], cur[2]);
        Vector3 r = b - a * v;
        double e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        if (e < tol) {
            x = v;
            return k;
        }
    }
    return -1;
}

// 超松弛迭代：在高斯-赛德尔的更新量上乘系数 omega；返回轮数，omega 不在 0 到 2 之间直接报出。
int Matrix3::solveBySOR(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double omega, double tol, int maxRounds, long long& ops) {
    // 先把输出与计数清零：任何一条不满足，都交回一份干净结果。
    x = Vector3(0.0, 0.0, 0.0);
    ops = 0;
    // 两道挡在开工前：不保证收敛、或 omega 越界，都不硬算。
    if (jacobiContraction(a) >= 1.0) return -1;
    if (omega <= 0.0 || omega >= 2.0) return -1;
    double rhs[3] = { b.x, b.y, b.z };
    double cur[3] = { guess.x, guess.y, guess.z };
    for (int k = 1; k <= maxRounds; ++k) {
        for (int i = 0; i < 3; ++i) {
            double s = rhs[i];
            for (int j = 0; j < 3; ++j) {
                if (j == i) continue;
                s = s - a.m[i][j] * cur[j];
                ++ops;
            }
            // 先算出高斯-赛德尔会给的新值，再按 omega 决定这一步走多远。
            double gs = s / a.m[i][i];
            ++ops;
            cur[i] = cur[i] + omega * (gs - cur[i]);
            ++ops;
        }
        Vector3 v = Vector3(cur[0], cur[1], cur[2]);
        Vector3 r = b - a * v;
        double e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        if (e < tol) {
            x = v;
            return k;
        }
    }
    return -1;
}



// 造三个点的设计方向：第一行是常数项方向，第二行是横坐标方向，第三行是与前两行都垂直的工具方向。
Matrix3 Matrix3::lineDesign(double eps) {
    Matrix3 a;
    double xs[3] = { 1.0, 1.0 + eps, 1.0 + 2.0 * eps };
    for (int i = 0; i < 3; ++i) {
        a.m[0][i] = 2.0;
        a.m[1][i] = 2.0 * xs[i];
    }
    // 叉乘造出与前两行都垂直的方向：凑成 3 阶方阵，好复用第 13 天的 3 阶镜面反射 QR 分解。
    a.m[2][0] = a.m[0][1] * a.m[1][2] - a.m[0][2] * a.m[1][1];
    a.m[2][1] = a.m[0][2] * a.m[1][0] - a.m[0][0] * a.m[1][2];
    a.m[2][2] = a.m[0][0] * a.m[1][1] - a.m[0][1] * a.m[1][0];
    return a;
}

// 造三个点的观测值：真线是 2 加 3 乘 x，再加一段与两个拟合方向都垂直的小噪声。
Vector3 Matrix3::lineObservations(double eps, double noise) {
    double xs[3] = { 1.0, 1.0 + eps, 1.0 + 2.0 * eps };
    double d[3] = { -1.0, 2.0, -1.0 };
    double y[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < 3; ++i) y[i] = 2.0 + 3.0 * xs[i] + noise * d[i];
    return Vector3(y[0], y[1], y[2]);
}

// 量「整体差得最少」：把两个系数代回前两列，算三个点的残差平方和。
double Matrix3::lineResidualSum(const Matrix3& a, const Vector3& b, const Vector3& c) {
    Matrix3 A = a.transpose();
    double bv[3] = { b.x, b.y, b.z };
    double sum = 0.0;
    for (int i = 0; i < 3; ++i) {
        double e = A.m[i][0] * c.x + A.m[i][1] * c.y - bv[i];
        sum = sum + e * e;
    }
    return sum;
}

// 第一条路：先造正规方程 G 乘 c 等于 g，再解左上 2 乘 2 的对称正定系统。
Vector3 Matrix3::fitLineByNormalEquation(const Matrix3& a, const Vector3& b, long long& ops) {
    ops = 0;
    // 造正规方程：用现成的转置和矩阵乘法，按 Day12、Day13 尺子的口径不逐笔计 ops。
    Matrix3 G = a * a.transpose();
    Vector3 g = a * b;
    // 2 乘 2 的 Cholesky 风格求解：先拆 G 等于 L 乘 L 的转置，再前代、回代。
    double l00 = std::sqrt(G.m[0][0]);
    double l10 = G.m[1][0] / l00;
    ++ops;
    double l11 = std::sqrt(G.m[1][1] - l10 * l10);
    ++ops;
    double y0 = g.x / l00;
    ++ops;
    double y1 = (g.y - l10 * y0) / l11;
    ++ops;
    ++ops;
    double c1 = y1 / l11;
    ++ops;
    double c0 = (y0 - l10 * c1) / l00;
    ++ops;
    ++ops;
    return Vector3(c0, c1, 0.0);
}

// 第二条路：调第 13 天的镜面反射 QR 分解，绕开 G，只回代 r 左上 2 乘 2。
Vector3 Matrix3::fitLineByQR(const Matrix3& a, const Vector3& b, long long& ops) {
    ops = 0;
    Matrix3 q;
    Matrix3 r;
    // 第 13 天的函数按它自己的固定口径记 31 笔乘除，今天不改它、也不重审。
    householderQR(a, q, r, ops);
    // q 的行是正交单位方向，正好拿它乘 b 得到回代要用的右端。
    Vector3 qtb = q * b;
    // 只解左上 2 乘 2 的上三角系统，工具列那一行一列不参与拟合。
    double c1 = qtb.y / r.m[1][1];
    ++ops;
    double c0 = (qtb.x - r.m[0][1] * c1) / r.m[0][0];
    ++ops;
    ++ops;
    return Vector3(c0, c1, 0.0);
}



// 造一个对称矩阵：主对角全是 diag，其余格子全是 off；这族矩阵的主方向能手算出来。
Matrix3 Matrix3::stretchMatrix(double diag, double off) {
    Matrix3 a;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            a.m[i][j] = (i == j) ? diag : off;
        }
    }
    return a;
}

// 手算这族矩阵的主倍数：每行加起来是 diag 加 2 乘 off，也就是 (1,1,1) 方向被拉长的倍数。
double Matrix3::handDominantValue(double diag, double off) {
    return diag + 2.0 * off;
}

// 量一个单位方向被拉长多少倍：A 乘方向再点乘自己；长度是 1，不用做除法。
double Matrix3::stretchFactor(const Matrix3& a, const Vector3& unit, long long& ops) {
    ops = 0;
    double u[3] = { unit.x, unit.y, unit.z };
    double au[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            au[i] = au[i] + a.m[i][j] * u[j];
            ++ops;
        }
    }
    double value = 0.0;
    for (int i = 0; i < 3; ++i) {
        value = value + u[i] * au[i];
        ++ops;
    }
    return value;
}

// 量「方向不变只被拉长」还差多少：A 乘方向 减去 倍数乘方向，取最大绝对分量。
double Matrix3::eigenResidual(const Matrix3& a, const Vector3& unit, double value, long long& ops) {
    ops = 0;
    double u[3] = { unit.x, unit.y, unit.z };
    double au[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            au[i] = au[i] + a.m[i][j] * u[j];
            ++ops;
        }
    }
    double worst = 0.0;
    for (int i = 0; i < 3; ++i) {
        double gap = au[i] - value * u[i];
        ++ops;
        double ag = std::fabs(gap);
        if (ag > worst) worst = ag;
    }
    return worst;
}

// 幂法：一遍遍用矩阵乘方向、每轮把长度拉回 1，直到方向几乎不再变；返回轮数，负 1 表示轮数用尽。
int Matrix3::powerIteration(const Matrix3& a, const Vector3& guess, Vector3& direction, double& value, double tol, int maxRounds, long long& ops, int& sqrtCount) {
    ops = 0;
    sqrtCount = 0;
    double cur[3] = { guess.x, guess.y, guess.z };
    // 先把起点也拉成单位长度，让两轮之间能直接比方向。
    double s = 0.0;
    for (int i = 0; i < 3; ++i) {
        s = s + cur[i] * cur[i];
        ++ops;
    }
    double len = std::sqrt(s);
    ++sqrtCount;
    for (int i = 0; i < 3; ++i) {
        cur[i] = cur[i] / len;
        ++ops;
    }
    int rounds = -1;
    for (int k = 0; k < maxRounds; ++k) {
        // 一轮相乘：矩阵三行分别和当前方向点乘，得到一根新箭头。
        double next[3] = { 0.0, 0.0, 0.0 };
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                next[i] = next[i] + a.m[i][j] * cur[j];
                ++ops;
            }
        }
        // 把新箭头的长度拉回 1，只留下方向。
        double ns = 0.0;
        for (int i = 0; i < 3; ++i) {
            ns = ns + next[i] * next[i];
            ++ops;
        }
        double nlen = std::sqrt(ns);
        ++sqrtCount;
        for (int i = 0; i < 3; ++i) {
            next[i] = next[i] / nlen;
            ++ops;
        }
        // 方向几乎不再变就停：取三个分量里差得最大的那个和容差比。
        double diff = 0.0;
        for (int i = 0; i < 3; ++i) {
            double d = std::fabs(next[i] - cur[i]);
            if (d > diff) diff = d;
        }
        for (int i = 0; i < 3; ++i) {
            cur[i] = next[i];
        }
        if (diff < tol) {
            rounds = k + 1;
            break;
        }
    }
    // 轮数用尽就明确报出：方向和倍数都清零，不交回半截结果。
    if (rounds < 0) {
        direction = Vector3(0.0, 0.0, 0.0);
        value = 0.0;
        return -1;
    }
    direction = Vector3(cur[0], cur[1], cur[2]);
    // 倍数由最终方向自己量出来：A 乘方向再点乘自己，长度已是 1，不用除。
    double au[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            au[i] = au[i] + a.m[i][j] * cur[j];
            ++ops;
        }
    }
    value = 0.0;
    for (int i = 0; i < 3; ++i) {
        value = value + cur[i] * au[i];
        ++ops;
    }
    return rounds;
}



// 由三维点云造散布矩阵：先算中心，再把每个点减去中心后的外积累加，最后除以点数。
Matrix3 Matrix3::scatterFromPoints(const Vector3* points, int count) {
    double center[3] = { 0.0, 0.0, 0.0 };
    for (int i = 0; i < count; ++i) {
        center[0] = center[0] + points[i].x;
        center[1] = center[1] + points[i].y;
        center[2] = center[2] + points[i].z;
    }
    double div = 1.0 / static_cast<double>(count);
    for (int t = 0; t < 3; ++t) {
        center[t] = center[t] * div;
    }
    Matrix3 s = Matrix3(0.0);
    for (int i = 0; i < count; ++i) {
        double d[3] = { points[i].x - center[0], points[i].y - center[1], points[i].z - center[2] };
        for (int p = 0; p < 3; ++p) {
            for (int q = 0; q < 3; ++q) {
                s.m[p][q] = s.m[p][q] + d[p] * d[q];
            }
        }
    }
    for (int p = 0; p < 3; ++p) {
        for (int q = 0; q < 3; ++q) {
            s.m[p][q] = s.m[p][q] * div;
        }
    }
    return s;
}

// 量「还没消干净」：上三角三个非对角格里，绝对值最大的那一格。
double Matrix3::offDiagonalMax(const Matrix3& a) {
    double best = std::fabs(a.m[0][1]);
    double v = std::fabs(a.m[0][2]);
    if (v > best) best = v;
    v = std::fabs(a.m[1][2]);
    if (v > best) best = v;
    return best;
}

// 一次平面旋转：把 (p,q) 那一格消成 0，其余行列和方向矩阵跟着同一个旋转走。
void Matrix3::rotatePair(Matrix3& a, Matrix3& vectors, int p, int q, int& sqrtCount) {
    double off = a.m[p][q];
    double app = a.m[p][p];
    double aqq = a.m[q][q];
    // 转角由两格对角和这一格非对角算出；两格对角相等时 theta 为 0，转角正好 45 度。
    double theta = 0.5 * (aqq - app) / off;
    // t 是转角的正切，用这个写法躲开两个接近数相减，接第 5 天的老毛病。
    double den = std::fabs(theta) + std::sqrt(theta * theta + 1.0);
    ++sqrtCount;
    double t = (theta >= 0.0 ? 1.0 : -1.0) / den;
    // c 是转角的余弦，s 是正弦；旋转保持长度不变，开方按第 10 天口径单独计数。
    double c = 1.0 / std::sqrt(t * t + 1.0);
    ++sqrtCount;
    double s = t * c;
    // 两格对角分别减去、加上同一个量，这一格非对角直接归零。
    double h = t * off;
    a.m[p][p] = app - h;
    a.m[q][q] = aqq + h;
    a.m[p][q] = 0.0;
    a.m[q][p] = 0.0;
    // 第三个方向上的两格也跟着转，先存旧值再写回，保持对称。
    for (int k = 0; k < 3; ++k) {
        if (k == p || k == q) continue;
        double akp = a.m[k][p];
        double akq = a.m[k][q];
        a.m[k][p] = c * akp - s * akq;
        a.m[p][k] = a.m[k][p];
        a.m[k][q] = s * akp + c * akq;
        a.m[q][k] = a.m[k][q];
    }
    // 三根方向按列摆放，也跟着同一个旋转走。
    for (int k = 0; k < 3; ++k) {
        double vkp = vectors.m[k][p];
        double vkq = vectors.m[k][q];
        vectors.m[k][p] = c * vkp - s * vkq;
        vectors.m[k][q] = s * vkp + c * vkq;
    }
}

// 用一次次平面旋转把对称矩阵彻底拆开：对角就是三个倍数，方向矩阵的列就是三根方向。
int Matrix3::symmetricEigen(const Matrix3& a, Matrix3& vectors, double values[3], double tol, int maxRounds, int& sqrtCount) {
    sqrtCount = 0;
    Matrix3 w = a;
    vectors.setIdentity();
    int rounds = -1;
    for (int k = 0; k < maxRounds; ++k) {
        // 每轮先挑上三角里绝对值最大的那一对，转掉它。
        int p = 0;
        int q = 1;
        double best = std::fabs(w.m[0][1]);
        double v = std::fabs(w.m[0][2]);
        if (v > best) { p = 0; q = 2; best = v; }
        v = std::fabs(w.m[1][2]);
        if (v > best) { p = 1; q = 2; best = v; }
        if (best <= tol) { rounds = k; break; }
        rotatePair(w, vectors, p, q, sqrtCount);
    }
    // 轮数用尽就明确报出：方向和倍数全部清零，不留下半截结果。
    if (rounds < 0) {
        vectors = Matrix3(0.0);
        values[0] = 0.0;
        values[1] = 0.0;
        values[2] = 0.0;
        return -1;
    }
    values[0] = w.m[0][0];
    values[1] = w.m[1][1];
    values[2] = w.m[2][2];
    // 把三个倍数从大到小排好，方向矩阵的列跟着换位置；手写比较交换，不用额外头文件。
    for (int i = 0; i < 2; ++i) {
        for (int j = i + 1; j < 3; ++j) {
            if (values[j] > values[i]) {
                double tv = values[i];
                values[i] = values[j];
                values[j] = tv;
                for (int r = 0; r < 3; ++r) {
                    double tc = vectors.m[r][i];
                    vectors.m[r][i] = vectors.m[r][j];
                    vectors.m[r][j] = tc;
                }
            }
        }
    }
    return rounds;
}

// 量「拆得对不对」：先算 V 乘对角，再乘 V 的转置，与原矩阵逐格比，取最大绝对差。
double Matrix3::reconstructionResidual(const Matrix3& a, const Matrix3& vectors, const double values[3]) {
    double tmp[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 3; ++k) {
            tmp[i][k] = vectors.m[i][k] * values[k];
        }
    }
    double worst = 0.0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s = s + tmp[i][k] * vectors.m[j][k];
            }
            double gap = std::fabs(s - a.m[i][j]);
            if (gap > worst) worst = gap;
        }
    }
    return worst;
}




// 造 A 的转置乘 A：第 i 行第 j 列，是 A 的第 i 列和第 j 列逐格相乘再累加。
// 这样得到的矩阵一定对称，因为第 i 列点乘第 j 列和第 j 列点乘第 i 列是同一个数。
Matrix3 Matrix3::gramMatrix(const Matrix3& a) {
    Matrix3 g = Matrix3(0.0);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s = s + a.m[k][i] * a.m[k][j];
            }
            g.m[i][j] = s;
        }
    }
    return g;
}

// 三个倍数开方就是三个拉伸倍数。A 的转置乘 A 理论上不会有负倍数，
// 但浮点误差可能给出很小的负数，钳到 0 再开方；开方按第 10 天口径单独计数。
void Matrix3::singularValuesFromGram(const double values[3], double sigma[3], int& sqrtCount) {
    sqrtCount = 0;
    for (int k = 0; k < 3; ++k) {
        double lam = (values[k] >= 0.0) ? values[k] : 0.0;
        sigma[k] = std::sqrt(lam);
        ++sqrtCount;
    }
}

// 另一边的三根方向：第 j 列等于 A 乘 V 的第 j 列，再除以第 j 个拉伸倍数。
// 拉伸倍数为 0 时这一列算不出来，明确留成 0；怎么处理留给第 19 天。
void Matrix3::leftVectorsFromGram(const Matrix3& a, const Matrix3& right, const double sigma[3], Matrix3& left) {
    left = Matrix3(0.0);
    for (int j = 0; j < 3; ++j) {
        if (sigma[j] == 0.0) continue;
        double inv = 1.0 / sigma[j];
        for (int i = 0; i < 3; ++i) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s = s + a.m[i][k] * right.m[k][j];
            }
            left.m[i][j] = s * inv;
        }
    }
}

// 奇异值分解主函数：只转一边。先造 A 的转置乘 A，交给第 17 天的旋转分解，
// 得到右边方向 V 与三个倍数；开方得拉伸倍数，再由 A 和 V 直接算出左边方向 U。
// A 乘 A 的转置一次都不用分解，这就是「只转一边的拆法」。
int Matrix3::svdByGram(const Matrix3& a, Matrix3& left, double sigma[3], Matrix3& right, double tol, int maxRounds, int& sqrtCount) {
    Matrix3 g = gramMatrix(a);
    double values[3] = { 0.0, 0.0, 0.0 };
    int rounds = symmetricEigen(g, right, values, tol, maxRounds, sqrtCount);
    // 轮数用尽就明确报出：两边方向和倍数全部清零，不留下半截结果。
    if (rounds < 0) {
        left = Matrix3(0.0);
        sigma[0] = 0.0;
        sigma[1] = 0.0;
        sigma[2] = 0.0;
        return -1;
    }
    int extra = 0;
    singularValuesFromGram(values, sigma, extra);
    sqrtCount = sqrtCount + extra;
    leftVectorsFromGram(a, right, sigma, left);
    return rounds;
}

// 量「乘回去差多少」：先算 U 乘 Σ，再乘 V 的转置，与原矩阵九个格子逐个比。
double Matrix3::svdReconstructionResidual(const Matrix3& a, const Matrix3& left, const double sigma[3], const Matrix3& right) {
    double tmp[3][3];
    for (int i = 0; i < 3; ++i) {
        for (int k = 0; k < 3; ++k) {
            tmp[i][k] = left.m[i][k] * sigma[k];
        }
    }
    double worst = 0.0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s = s + tmp[i][k] * right.m[j][k];
            }
            double gap = std::fabs(s - a.m[i][j]);
            if (gap > worst) worst = gap;
        }
    }
    return worst;
}




// 按阈值把三个拉伸倍数换成倒数或 0：严格大于阈值才取倒数，其余直接放 0。
// σ 等于 0 时不能除，σ 很小时倒数特别大，会把噪声放大，这两种都归到「丢掉」。
// 交回的 kept 就是保留根数，今天拿它量「丢了多少」。
void Matrix3::truncatedReciprocal(const double sigma[3], double cutoff, double inv[3], int& kept) {
    kept = 0;
    for (int k = 0; k < 3; ++k) {
        if (sigma[k] > cutoff) {
            inv[k] = 1.0 / sigma[k];
            ++kept;
        }
        else {
            inv[k] = 0.0;
        }
    }
}

// 造伪逆矩阵：第 18 天已经把 A 拆成 U 乘 Σ 乘 V 的转置，这里只把 Σ 换成 Σ⁺。
// Σ⁺ 的第 j 格是 1 除以 σ 的第 j 个，或者 0。第 18 天算不出来的那一列 U，
// 在 Σ⁺ 里对应的是 0，乘上去整项消失，所以不需要补它——那正是昨天留下的问题。
Matrix3 Matrix3::pseudoInverseBySVD(const Matrix3& a, double cutoff, double inv[3],
    int& kept, int& sqrtCount, int& rounds) {
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    rounds = svdByGram(a, u, sigma, v, 1e-14, 50, sqrtCount);
    Matrix3 pinv = Matrix3(0.0);
    // 轮数用尽就明确报出：全部清零，不留下半截结果。
    if (rounds < 0) {
        kept = 0;
        inv[0] = 0.0; inv[1] = 0.0; inv[2] = 0.0;
        return pinv;
    }
    truncatedReciprocal(sigma, cutoff, inv, kept);
    // A⁺ 的第 i 行第 j 列，等于三根方向各自贡献的和：V 的第 k 列分量乘倒数再乘 U 的第 k 列分量。
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s = s + (v.m[i][k] * inv[k]) * u.m[j][k];
            }
            pinv.m[i][j] = s;
        }
    }
    return pinv;
}

// 解方程 R 乘 x 约等于 b：不必把伪逆矩阵整个摆出来，按三根方向逐根累加即可。
// 第 k 根方向先量 b 在 U 的第 k 列上投影多少，乘上倒数，再加回 V 的第 k 列那一根。
// 被丢掉的那些根倒数是 0，整项跳过，一步都不会除以 0。
Vector3 Matrix3::solveByPseudoInverse(const Matrix3& a, const Vector3& b, double cutoff,
    int& kept, int& sqrtCount, int& rounds) {
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    rounds = svdByGram(a, u, sigma, v, 1e-14, 50, sqrtCount);
    Vector3 x = Vector3(0.0, 0.0, 0.0);
    if (rounds < 0) {
        kept = 0;
        return x;
    }
    double inv[3] = { 0.0, 0.0, 0.0 };
    truncatedReciprocal(sigma, cutoff, inv, kept);
    for (int k = 0; k < 3; ++k) {
        if (inv[k] == 0.0) continue;
        Vector3 uk = Vector3(u.m[0][k], u.m[1][k], u.m[2][k]);
        double proj = (uk.x * b.x + uk.y * b.y) + uk.z * b.z;
        double scale = inv[k] * proj;
        x = x + Vector3(v.m[0][k] * scale, v.m[1][k] * scale, v.m[2][k] * scale);
    }
    return x;
}

// 量残差长度：先算 A 乘 x，减掉想达到的 b，再取这根三维箭头的长度。
double Matrix3::residualNorm(const Matrix3& a, const Vector3& x, const Vector3& b) {
    Vector3 r = (a * x) - b;
    return r.length();
}

// 验 Penrose 第一条：A 乘 A⁺ 再乘 A 应该和 A 一模一样，九格逐个比取最大绝对差。
// 这是不靠分解过程自证的独立尺子；中间的 A 乘 A⁺ 同时是往列空间的投影矩阵。
double Matrix3::pseudoInversePenroseResidual(const Matrix3& a, const Matrix3& pinv) {
    Matrix3 proj = a * pinv;
    Matrix3 aaa = proj * a;
    double worst = 0.0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double gap = std::fabs(aaa.m[i][j] - a.m[i][j]);
            if (gap > worst) worst = gap;
        }
    }
    return worst;
}




// 把三个拉伸倍数换成滤波因子：f 等于 σ 除以 σ 平方加 μ 平方。
// μ 等于 0 时 f 就是 1 除以 σ，退回第 19 天的伪逆倒数；μ 越大，小的 σ 先被压下去。
// σ 为 0 或分母为 0 时直接放 0，不做除法，跟第 18、19 天算不动就清零同一条规矩。
void Matrix3::regularizedFactors(const double sigma[3], double mu, double factor[3]) {
    double m2 = mu * mu;
    for (int k = 0; k < 3; ++k) {
        double den = sigma[k] * sigma[k] + m2;
        factor[k] = (sigma[k] > 0.0 && den > 0.0) ? sigma[k] / den : 0.0;
    }
}

// 收缩因子 g 等于 σ 平方除以 σ 平方加 μ 平方：真解在第 k 根上被保留的比例。
// μ 等于 0 时三根都是 1，一根不压；μ 很大时三根都趋向 0，解被压向零向量。
void Matrix3::shrinkFactors(const double sigma[3], double mu, double gain[3]) {
    double m2 = mu * mu;
    for (int k = 0; k < 3; ++k) {
        double s2 = sigma[k] * sigma[k];
        double den = s2 + m2;
        gain[k] = (den > 0.0) ? s2 / den : 0.0;
    }
}

// 有效条件数：三根已按第 18 天排好序，取最大的 σ 平方加 μ 平方除以最小的。
// μ 等于 0 时就是 σ₁ 平方除以 σ₃ 平方，正好是第 15 天说的「难算程度被平方」。
// μ 增大时分子分母加同一个数，倍数单调降向 1，这把「换稳定」变成能读出来的数。
double Matrix3::regularizedConditionNumber(const double sigma[3], double mu) {
    double m2 = mu * mu;
    double den = sigma[2] * sigma[2] + m2;
    if (den == 0.0) return 0.0;
    return (sigma[0] * sigma[0] + m2) / den;
}

// 解方程 A 乘 x 约等于 b：复用第 18 天的只转一边拆法，把第 19 天的倒数换成滤波因子。
// 第 k 根方向先量 b 在 U 的第 k 列上投影多少，乘上滤波因子，再加回 V 的第 k 列那一根。
// 轮数用尽时全部清零交回，跟第 18、19 天同一条规矩；被压没的那些根整项跳过。
Vector3 Matrix3::solveByTikhonov(const Matrix3& a, const Vector3& b, double mu,
    int& sqrtCount, int& rounds) {
    Matrix3 u = Matrix3(0.0);
    Matrix3 v = Matrix3(0.0);
    double sigma[3] = { 0.0, 0.0, 0.0 };
    rounds = svdByGram(a, u, sigma, v, 1e-14, 50, sqrtCount);
    Vector3 x = Vector3(0.0, 0.0, 0.0);
    if (rounds < 0) return x;
    double factor[3] = { 0.0, 0.0, 0.0 };
    regularizedFactors(sigma, mu, factor);
    for (int k = 0; k < 3; ++k) {
        if (factor[k] == 0.0) continue;
        Vector3 uk = Vector3(u.m[0][k], u.m[1][k], u.m[2][k]);
        double proj = (uk.x * b.x + uk.y * b.y) + uk.z * b.z;
        double scale = factor[k] * proj;
        x = x + Vector3(v.m[0][k] * scale, v.m[1][k] * scale, v.m[2][k] * scale);
    }
    return x;
}

// 量目标函数：拟合那部分（残差平方）加上约束那部分（μ 平方乘解长度平方）。
// 解就是让这个数最小的向量；μ 等于 0 时只剩残差平方，退回第 15 天的最小二乘。
double Matrix3::regularizedObjective(const Matrix3& a, const Vector3& x, const Vector3& b, double mu) {
    Vector3 r = (a * x) - b;
    double fit = r.lengthSquared();
    double penalty = x.lengthSquared();
    return fit + (mu * mu) * penalty;
}





// 量二次目标函数：φ(x) 等于二分之一乘 x 点乘 A 乘 x，再减掉 b 点乘 x。
// 对称正定时这个碗只有一个最低点，求最低点和解 A 乘 x 等于 b 是同一件事。
double Matrix3::quadraticObjective(const Matrix3& a, const Vector3& x, const Vector3& b) {
    Vector3 ax = a * x;
    return 0.5 * x.dot(ax) - b.dot(x);
}

// 量 A-共轭：先算 A 乘 q，再和 p 点乘。普通垂直是 p 点乘 q，两者只在 A 是单位阵时才一样。
double Matrix3::conjugateProduct(const Matrix3& a, const Vector3& p, const Vector3& q) {
    Vector3 aq = a * q;
    return p.dot(aq);
}

// 直接拆一次的乘除笔数：Cholesky 分解加前代回代，按 n 阶逐笔公式数出来。
// 只是成本模型，不是在本机拿 n 阶大矩阵实跑；n 等于 3 时给 19 笔，与第 10 天实测口径一致。
long long Matrix3::directSolveOps(int n) {
    long long total = 0;
    for (int j = 0; j < n; ++j) {
        total += j;
        for (int i = j + 1; i < n; ++i) total += j + 1;
    }
    total += (long long)n * (n + 1);
    return total;
}

// 共轭梯度走 rounds 轮的乘除笔数：起始 n 平方加 n 笔，每轮 n 平方加 3n 加 1 笔，轮间 2n 加 1 笔。
// rounds 由调用方给定，不是算出来的；这个公式和下面 CG 实现里的 12、19、7 是同一套。
long long Matrix3::cgSolveOps(int n, int rounds) {
    if (rounds <= 0) return 0;
    long long baseOps = (long long)n * n + n;
    long long perRound = (long long)n * n + 3 * n + 1;
    long long between = 2 * n + 1;
    return baseOps + rounds * perRound + (rounds - 1) * between;
}

// 共轭梯度：先挡住不够格的矩阵，再每轮沿一根 A-共轭的新方向走。
// r 是残差，p 是这一轮要沿的方向，alpha 是这一轮走多远，beta 是把上一轮方向掺进来多少。
// 前提不满足、分母为 0 或轮数用尽，都交回负 1 和清零的解，不把半截答案冒充结果。
int Matrix3::solveByConjugateGradient(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops) {
    x = Vector3(0.0, 0.0, 0.0);
    ops = 0;
    // 复用第 10 天现成的两个判定，不另写一套：不对称或不正定就不接。
    if (!isSymmetric(a, 1e-12)) return -1;
    if (!isPositiveDefiniteByMinors(a)) return -1;
    Vector3 cur = guess;
    Vector3 r = b - a * cur;
    // 起始一步：A 乘 x 九笔，r 点乘 r 三笔，合计 12 笔。
    ops = 12;
    double e = std::fabs(r.x);
    if (std::fabs(r.y) > e) e = std::fabs(r.y);
    if (std::fabs(r.z) > e) e = std::fabs(r.z);
    if (e < tol) { x = cur; return 0; }
    double rr = r.dot(r);
    Vector3 p = r;
    for (int k = 1; k <= maxRounds; ++k) {
        Vector3 ap = a * p;
        double den = p.dot(ap);
        // 对称正定保证 p 点乘 Ap 大于 0；真碰到 0 也按「算不动就清零」处理。
        if (den == 0.0) return -1;
        double alpha = rr / den;
        cur = cur + p * alpha;
        r = r + ap * (-alpha);
        // 一轮核心：A 乘 p 九笔、p 点乘 Ap 三笔、alpha 一除、x 与 r 各三笔，共 19 笔。
        ops += 19;
        e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        if (e < tol) { x = cur; return k; }
        double rn = r.dot(r);
        double beta = rn / rr;
        p = r + p * beta;
        rr = rn;
        // 没收敛才多这七笔：r 点乘 r 三笔、beta 一除、p 更新三笔。
        ops += 7;
    }
    return -1;
}

// 最速下降：每轮只沿当前残差走，不记上一轮方向，所以同一根方向会反复走。
// 乘除口径与共轭梯度完全一样：起始 12、每轮核心 19、没收敛再多 3 笔重算 r 点乘 r。
int Matrix3::solveBySteepestDescent(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops) {
    x = Vector3(0.0, 0.0, 0.0);
    ops = 0;
    if (!isSymmetric(a, 1e-12)) return -1;
    if (!isPositiveDefiniteByMinors(a)) return -1;
    Vector3 cur = guess;
    Vector3 r = b - a * cur;
    ops = 12;
    // 起点本来就是解时直接交回，别让全零残差在下面撞上分母为 0。
    double e0 = std::fabs(r.x);
    if (std::fabs(r.y) > e0) e0 = std::fabs(r.y);
    if (std::fabs(r.z) > e0) e0 = std::fabs(r.z);
    if (e0 < tol) { x = cur; return 0; }
    double rr = r.dot(r);
    for (int k = 1; k <= maxRounds; ++k) {
        Vector3 ar = a * r;
        double den = r.dot(ar);
        if (den == 0.0) return -1;
        double alpha = rr / den;
        cur = cur + r * alpha;
        r = r + ar * (-alpha);
        ops += 19;
        double e = std::fabs(r.x);
        if (std::fabs(r.y) > e) e = std::fabs(r.y);
        if (std::fabs(r.z) > e) e = std::fabs(r.z);
        if (e < tol) { x = cur; return k; }
        rr = r.dot(r);
        ops += 3;
    }
    return -1;
}