#pragma once
#include "Vector3.h"
#include "Common.h"

struct Matrix4;   // 前向声明，用于互转
struct EulerAngles;

struct Matrix3 {
public:
    double m[3][3];

    // 构造
    Matrix3();                              // 单位矩阵
    Matrix3(double val);                    // 所有元素填充 val
    Matrix3(const double arr[3][3]);        // 从二维数组构造

    // 静态工厂
    static Matrix3 identity();
    static Matrix3 rotationX(double rad);
    static Matrix3 rotationY(double rad);
    static Matrix3 rotationZ(double rad);

    // 运算
    Matrix3 operator*(const Matrix3& other) const;
    Vector3 operator*(const Vector3& v) const;   // 变换向量
    // 转置
    Matrix3 transpose() const;

    // 设置
    void setIdentity();
    void setRotationX(double rad);
    void setRotationY(double rad);
    void setRotationZ(double rad);

    // 与 Matrix4 互转
    Matrix4 toMatrix4() const;               // 补全第四行第四列为 [0,0,0,1]
    void fromMatrix4(const Matrix4& mat4);   // 提取左上角 3x3 子矩阵

    // 工具
    bool isApprox(const Matrix3& other, double eps = 1e-9) const;

    // 求行列式
    double determinant() const;

    // 求逆
    Matrix3 inverse() const;   // 假设行列式不为零

    //欧拉角转正交矩阵
    static Matrix3 fromEulerAngles(const EulerAngles angles);

    //正交矩阵转欧拉角
    EulerAngles toEulerAngles() const;

    // 是否是正交矩阵
    bool isOrthogonal() const;

    // 造一个三行几乎一样的矩阵：eps 越小，这个方程组越难算准。
    static Matrix3 nearlySingular(double eps);

    // 量一个矩阵「一行加起来最多有多大」：每行取绝对值相加，返回最大的那行。
    static double rowSumNorm(const Matrix3& a);

    // 事先算出「右端差一点点，解最多差多少倍」：矩阵大小乘上它逆矩阵的大小。
    static double conditionNumberByRowSum(const Matrix3& a);

    // 用项目里现成的求逆解方程组 A*x=b：解就是 A 的逆乘右端。
    static Vector3 solveByInverse(const Matrix3& a, const Vector3& b);

    // 造一个第一列第一个数特别小的矩阵：eps 越小，不选主元的消元越容易出错。
    static Matrix3 smallPivotMatrix(double eps);

    // 不选主元的高斯消元：直接拿对角线上那个数当除数，不换行。
    static Vector3 gaussNoPivot(const Matrix3& a, const Vector3& b);

    // 部分选主元的高斯消元：每步先在当前列往下找绝对值最大的那行换上来。
    static Vector3 gaussPartialPivot(const Matrix3& a, const Vector3& b);


    // 把矩阵拆成 L（对角全是 1 的下三角）和 U（上三角），使 a = L*U；ops 累计这次用了多少次乘除。
    static void luDecompose(const Matrix3& a, Matrix3& L, Matrix3& U, long long& ops);

    // 顺着解 L*y = b：L 是下三角，从上往下逐个把 y 算出来；ops 累计乘除次数。
    static Vector3 forwardSubstitute(const Matrix3& L, const Vector3& b, long long& ops);

    // 倒着解 U*x = y：U 是上三角，从下往上逐个把 x 算出来；ops 累计乘除次数。
    static Vector3 backSubstitute(const Matrix3& U, const Vector3& y, long long& ops);

    // 用拆好的 L、U 解一个右端：先顺着解再倒着解；分解只需做一次，ops 累计本次求解的乘除。
    static Vector3 solveByLU(const Matrix3& L, const Matrix3& U, const Vector3& b, long long& ops);


    // 判断矩阵对不对称：主对角线两边对应位置都相等才算对称。
    static bool isSymmetric(const Matrix3& a, double eps);

    // 用三个顺序主子式判断正定：三块行列式全大于零才算好脾气。
    static bool isPositiveDefiniteByMinors(const Matrix3& a);

    // 开方分解：把对称正定矩阵拆成 a = L * L 的转置；不够格返回 false 并把 L 清零，ops 累计乘除。
    static bool choleskyDecompose(const Matrix3& a, Matrix3& L, long long& ops);

    // 用拆好的 L 解一个右端：先顺着解 L*y=b，再把 L 转置当上三角倒着解，ops 累计乘除。
    static Vector3 solveByCholesky(const Matrix3& L, const Vector3& b, long long& ops);


    // 不开方分解：把对称矩阵拆成 a = L * D * L 的转置，L 对角全为 1，D 是对角数组；算不动返回 false 并把 L 与 d 清零，ops 累计乘除。
    static bool ldlDecompose(const Matrix3& a, Matrix3& L, double d[3], long long& ops);

    // 用拆好的 L 和 D 解一个右端：先解 L*y=b，再解 D*z=y，最后解 L 转置*x=z；D 里有零就明确返回 false 并把 x 清零。
    static bool solveByLDL(const Matrix3& L, const double d[3], const Vector3& b, Vector3& x, long long& ops);

    // 数出 D 里负数和零的个数：负数个数是负惯性指数，零的个数说明矩阵秩亏多少。
    static void diagonalSigns(const double d[3], int& negative, int& zero);


    // 经典掰法：每一步的投影系数都用「原来那一行」算，把三行掰成互相垂直的单位方向；ops 累计乘除。
    static Matrix3 gramSchmidtClassical(const Matrix3& a, long long& ops);

    // 修正掰法：每减一次就用「刚减完的当前行」重算投影系数，把三行掰成互相垂直的单位方向；ops 累计乘除。
    static Matrix3 gramSchmidtModified(const Matrix3& a, long long& ops);

    // 量「还不够垂直」的程度：Q 乘 Q 的转置减去单位阵后，绝对值最大的那一格。
    static double orthogonalityError(const Matrix3& q);


    // 造一面镜面反射矩阵：H = I 减 beta 乘 v 乘 v 的转置；H 对称、正交、保持长度。
    static Matrix3 householderMirror(const Vector3& v, double beta);

    // 用两面镜子把三行方向消成上三角：q 按行交回正交单位方向，r 是上三角，ops 累计消元里的乘除。
    static void householderQR(const Matrix3& a, Matrix3& q, Matrix3& r, long long& ops);

    // 量上三角下面还剩多少：理想是 0，用来确认该消掉的都消干净了。
    static double lowerTriangleResidual(const Matrix3& r);


    // 量「会不会越算越近」：造出雅可比迭代矩阵，用第 4 天现成的行和范数量它；小于 1 才保证收敛。
    static double jacobiContraction(const Matrix3& a);

    // 雅可比迭代：每轮整批用上一轮的旧值更新三个分量；返回轮数，负 1 表示不保证收敛或轮数用尽。
    static int solveByJacobi(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops);

    // 高斯-赛德尔迭代：一个分量刚算出来就立刻给本轮后面用；返回轮数。
    static int solveByGaussSeidel(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops);

    // 超松弛迭代：在高斯-赛德尔的更新量上乘系数 omega；返回轮数，omega 不在 0 到 2 之间直接报出。
    static int solveBySOR(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double omega, double tol, int maxRounds, long long& ops);



    // 造三个点的设计方向：三行分别是常数项方向、横坐标方向、凑成 3 阶的工具方向。
    static Matrix3 lineDesign(double eps);

    // 造三个点的观测值：真线加一段与两个拟合方向都垂直的小噪声。
    static Vector3 lineObservations(double eps, double noise);

    // 量「整体差得最少」：只用两个拟合方向算残差平方和，工具列不参与。
    static double lineResidualSum(const Matrix3& a, const Vector3& b, const Vector3& c);

    // 第一条路：先造正规方程再解左上 2 乘 2，返回两个拟合系数，第三格填 0。
    static Vector3 fitLineByNormalEquation(const Matrix3& a, const Vector3& b, long long& ops);

    // 第二条路：调第 13 天的镜面反射 QR，只回代左上 2 乘 2，返回两个拟合系数。
    static Vector3 fitLineByQR(const Matrix3& a, const Vector3& b, long long& ops);



    // 造一个对称矩阵：主对角全是 diag，其余格子全是 off；这族矩阵的主方向能手算出来。
    static Matrix3 stretchMatrix(double diag, double off);

    // 手算这族矩阵的主倍数：每行加起来是 diag 加 2 乘 off，也就是 (1,1,1) 方向被拉长的倍数。
    static double handDominantValue(double diag, double off);

    // 量一个单位方向被拉长多少倍：A 乘方向再点乘自己；长度是 1，不用做除法。
    static double stretchFactor(const Matrix3& a, const Vector3& unit, long long& ops);

    // 量「方向不变只被拉长」还差多少：A 乘方向 减去 倍数乘方向，取最大绝对分量。
    static double eigenResidual(const Matrix3& a, const Vector3& unit, double value, long long& ops);

    // 幂法：一遍遍相乘逼近主方向，交回方向、倍数、轮数、乘除笔数与开方次数；负 1 表示轮数用尽。
    static int powerIteration(const Matrix3& a, const Vector3& guess, Vector3& direction, double& value, double tol, int maxRounds, long long& ops, int& sqrtCount);



    // 由三维点云造散布矩阵：先算中心，再把每个点减去中心后的外积累加，最后除以点数。
    static Matrix3 scatterFromPoints(const Vector3* points, int count);

    // 量「还没消干净」：上三角三个非对角格里，绝对值最大的那一格。
    static double offDiagonalMax(const Matrix3& a);

    // 一次平面旋转：把选好的 (p,q) 那一格消成 0，方向矩阵的列跟着转；sqrtCount 累加开方次数。
    static void rotatePair(Matrix3& a, Matrix3& vectors, int p, int q, int& sqrtCount);

    // 用一次次平面旋转把对称矩阵彻底拆开：交回三个倍数（从大到小）和三根方向（按列摆）；负 1 表示轮数用尽。
    static int symmetricEigen(const Matrix3& a, Matrix3& vectors, double values[3], double tol, int maxRounds, int& sqrtCount);

    // 量「拆得对不对」：把方向和倍数乘回去，与原矩阵逐格比，取最大绝对差。
    static double reconstructionResidual(const Matrix3& a, const Matrix3& vectors, const double values[3]);



    // 造 A 的转置乘 A（Gram 矩阵）：对称，第 i 行第 j 列是 A 的第 i 列与第 j 列点乘。
    static Matrix3 gramMatrix(const Matrix3& a);

    // 从 Gram 矩阵的三个倍数开方得拉伸倍数；负数钳到 0，开方单独计数。
    static void singularValuesFromGram(const double values[3], double sigma[3], int& sqrtCount);

    // 另一边的三根方向不用再分解：第 j 列等于 A 乘 V 的第 j 列，再除以第 j 个拉伸倍数。
    static void leftVectorsFromGram(const Matrix3& a, const Matrix3& right, const double sigma[3], Matrix3& left);

    // 奇异值分解主函数：只转一边，交回左边方向、三个排好序的拉伸倍数、右边方向与轮数；负 1 表示轮数用尽。
    static int svdByGram(const Matrix3& a, Matrix3& left, double sigma[3], Matrix3& right, double tol, int maxRounds, int& sqrtCount);

    // 量「乘回去差多少」：按 A 等于 U 乘 Σ 乘 V 的转置重建，与原矩阵九格逐个比，取最大绝对差。
    static double svdReconstructionResidual(const Matrix3& a, const Matrix3& left, const double sigma[3], const Matrix3& right);



    // 按阈值把三个拉伸倍数换成倒数或 0；太小的丢掉，并数出保留几根。
    static void truncatedReciprocal(const double sigma[3], double cutoff, double inv[3], int& kept);

    // 造伪逆矩阵：复用第 18 天的只转一边拆法，按 V 乘 Σ⁺ 乘 U 的转置 组装，交回轮数与开方次数。
    static Matrix3 pseudoInverseBySVD(const Matrix3& a, double cutoff, double inv[3], int& kept, int& sqrtCount, int& rounds);

    // 解方程 R 乘 x 约等于 b：不摆出伪逆矩阵，按列累加，交回保留根数与开方次数。
    static Vector3 solveByPseudoInverse(const Matrix3& a, const Vector3& b, double cutoff, int& kept, int& sqrtCount, int& rounds);

    // 量残差长度：先算 A 乘 x，减掉 b，再取三维长度。
    static double residualNorm(const Matrix3& a, const Vector3& x, const Vector3& b);

    // 验 Penrose 第一条：A 乘 A⁺ 再乘 A，与 A 九格逐个比，取最大绝对差。
    static double pseudoInversePenroseResidual(const Matrix3& a, const Matrix3& pinv);



    // 把三个拉伸倍数换成滤波因子 σ/(σ²+μ²)；μ 为 0 时退化成倒数，σ 为 0 时放 0。
    static void regularizedFactors(const double sigma[3], double mu, double factor[3]);

    // 把三个拉伸倍数换成收缩因子 σ²/(σ²+μ²)，量真解在各根上被保留多少。
    static void shrinkFactors(const double sigma[3], double mu, double gain[3]);

    // 量加约束后的有效条件数：最大的 σ²+μ² 除以最小的 σ²+μ²，算不动时返回 0。
    static double regularizedConditionNumber(const double sigma[3], double mu);

    // 解方程：复用第 18 天拆法，三根方向各乘滤波因子后累加，交回轮数与开方次数。
    static Vector3 solveByTikhonov(const Matrix3& a, const Vector3& b, double mu, int& sqrtCount, int& rounds);

    // 量目标函数：残差平方加上 μ 平方乘解长度平方，解就是让这个数最小的向量。
    static double regularizedObjective(const Matrix3& a, const Vector3& x, const Vector3& b, double mu);



    // 量二次目标函数 φ(x) = ½ xᵀAx − bᵀx；对称正定时它的最低点正好是方程组的解。
    static double quadraticObjective(const Matrix3& a, const Vector3& x, const Vector3& b);

    // 量 A-共轭：pᵀAq，先算 A 乘 q 再和 p 点乘；跟普通点乘 p·q 不是一回事。
    static double conjugateProduct(const Matrix3& a, const Vector3& p, const Vector3& q);

    // 共轭梯度解方程：只接对称正定矩阵，交回轮数与乘除笔数，前提不满足时返回负 1。
    static int solveByConjugateGradient(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops);

    // 最速下降解方程：每轮只沿当前残差走，不记上一轮方向；乘除口径与上一条完全一样。
    static int solveBySteepestDescent(const Matrix3& a, const Vector3& b, const Vector3& guess, Vector3& x, double tol, int maxRounds, long long& ops);

    // 直接拆矩阵解一次的乘除笔数：按 n 阶 Cholesky 分解加前代回代的公式数出来，不是实测。
    static long long directSolveOps(int n);

    // 共轭梯度走 rounds 轮的乘除笔数：按每轮同一套公式数出来，rounds 由调用方给定。
    static long long cgSolveOps(int n, int rounds);

};

//欧拉角
struct EulerAngles {
    double yaw;   // 绕Y轴（偏航），弧度制
    double pitch; // 绕X轴（俯仰），弧度制
    double roll;  // 绕Z轴（滚转），弧度制

    EulerAngles() : yaw(0),pitch(0),roll(0) {}
    EulerAngles(double _yaw, double _pitch, double _roll) : yaw(_yaw),pitch(_pitch),roll(_roll) {}

    // 转角度制方便调试
    Vector3 toDegrees() {
        return Vector3(yaw * 180 / PI, pitch * 180 / PI, roll * 180 / PI);
    }

    //判断是否接近万向锁
    bool isGimbalLocked(double eps=EPS_REL) {
        return fabs(fabs(pitch) - PI / 2) < eps;
    }
};