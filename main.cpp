
#include <Novice.h>
#include <cmath>
#include <cassert>
#include <imgui.h>
#include <algorithm>

const char kWindowTitle[] = "LE2B_26";

typedef struct Vector3 {
	float x;
	float y;
	float z;
	Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
	Vector3& operator-=(const Vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
	Vector3& operator+=(const Vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
	Vector3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }
}Vector3;

typedef struct Matrix4x4 {
	float m[4][4];
}Matrix4x4;

struct Line {
	Vector3 origin;
	Vector3 diff;
};

struct Ray {
	Vector3 origin;
	Vector3 diff;
};

struct Segment {
	Vector3 origin;
	Vector3 diff;
};

struct Sphere {
	Vector3 center;
	float radius;
};

struct Plane {
	Vector3 normal;
	float distance;
};

struct Triangle {
	Vector3 vertices[3];
};

struct AABB {
	Vector3 min; // 各軸の最小値
	Vector3 max; // 各軸の最大値
};

struct Spring {
	Vector3 anchor;
	float naturalLength;
	float stiffness;
	float dampingCoefficient;
};

struct Ball {
	Vector3 position;
	Vector3 velocity;
	Vector3 acceleration;
	float mass;
	float radius;
	uint32_t color;
};

struct Pendulum {
	float length;      // 振り子の長さ
	float angle;       // 現在の角度 θ（ラジアン）
	float angularVel;  // 角速度
	float angularAcc;  // 角加速度
	Vector3 origin;    // 吊るしている支点の位置
};

Vector3 Add(const Vector3& v1, const Vector3& v2) {
	return { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}

Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
	Vector3 result;

	result.x = v1.x - v2.x;
	result.y = v1.y - v2.y;
	result.z = v1.z - v2.z;

	return result;
}

Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;

	for (int row = 0; row < 4; ++row) {
		for (int col = 0; col < 4; ++col) {
			result.m[row][col] = 0.0f;
			for (int k = 0; k < 4; ++k) {
				result.m[row][col] += m1.m[row][k] * m2.m[k][col];
			}
		}
	}

	return result;
}

Vector3 Multiply(float scalar, const Vector3& v1) {
	Vector3 result;

	result.x = v1.x * scalar;
	result.y = v1.y * scalar;
	result.z = v1.z * scalar;

	return result;
}

Vector3 operator+(const Vector3& v1, const Vector3& v2) { return Add(v1, v2); }
Vector3 operator-(const Vector3& v1, const Vector3& v2) { return Subtract(v1, v2); }
Vector3 operator*(float s, const Vector3& v) { return Multiply(s, v); }
Vector3 operator*(const Vector3& v, float s) { return s * v; }
Vector3 operator/(const Vector3& v, float s) { return Multiply(1.0f / s, v); }
Vector3 operator-(const Vector3& v) { return { -v.x, -v.y, -v.z }; }
Vector3 operator+(const Vector3& v) { return v; }
//Matrix4x4 operator+(const Matrix4x4& m1, const Matrix4x4& m2) { return Add(m1, m2); }
//Matrix4x4 operator-(const Matrix4x4& m1, const Matrix4x4& m2) { return Subtract(m1, m2); }
Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2) { return Multiply(m1, m2); }


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	const float PI = 3.14159265f;

	Segment segment{ {-2.0f, -1.0f, 0.0f}, {3.0f, 2.0f, 2.0f} };
	Line line{ {-2.0f, -1.0f, 0.0f}, {3.0f, 2.0f, 2.0f} };
	

	Triangle triangle{ {{-1.0f,0.0f, 0.0f}, {1.0f,0.0f,0.0f}, {0.0f, 2.0f, 0.0f}} };
	AABB aabb1{
		.min{-0.5f, -0.5f, -0.5f},
		.max{0.0f, 0.0f, 0.0f},
	};
	AABB aabb2{
		.min{0.2f, 0.2f, 0.2f},
		.max{1.0f,1.0f, 1.0f},
	};

	Vector3 point{ -1.5f, 0.6f, 0.6f };
	Vector3 cameraTranslate{ -1.0f, 0.0f,-6.49f };
	Vector3 cameraRotate{ 0.0f, 3.0f,-15.7f };
	Vector3 rotate{ 0.0f, 0.0f, 0.0f };
	Vector3 translate{ 0.0f, 0.0f, 5.57f };

	Vector3 hierarchyTranslate[3] = {
		{0.2f, 1.0f, 0.0f},
		{0.4f, 0.0f, 0.0f},
		{0.3f, 0.0f, 0.0f},
	};
	Vector3 hierarchyRotate[3] = {
		{0.0f, 0.0f, -6.8f},
		{0.0f, 0.0f, -1.4f},
		{0.0f, 0.0f, 0.0f},
	};
	Vector3 hierarchyScales[3] = {
		{1.0f, 1.0f, 1.0f},
		{1.0f, 1.0f, 1.0f},
		{1.0f, 1.0f, 1.0f},
	};

	Spring spring{
		.anchor{ 0.0f, 0.0f, 0.0f },     // 固定端
		.naturalLength = 1.0f,          // 自然長
		.stiffness = 100.0f,           // バネ定数
		.dampingCoefficient = 2.0f,    // 減衰係数
	};
	Pendulum pendulum{
	.length = 2.0f,
	.angle = PI / 4,         // 初期角度45度
	.angularVel = 0.0f,
	.angularAcc = 0.0f,
	.origin = {0.0f, 0.0f, 0.0f},
	};

	Plane plane{ {-0.2f,0.9f,-0.3f}, 0.0f };
	Ball ball{
		.position{ 0.8f, 1.2f, 0.3f },    // 初期位置
		.velocity{ 0.0f, 0.0f, 0.0f }, 
		.acceleration{0.0f, -9.8f, 0.0f},// 速度
		.mass = 2.0f,                    // 質量
		.radius = 0.05f,                 // 見た目用
		.color = 0x0000FF,            // 色 (青)
	};


	Vector3 Transform(const Vector3 & vector, const Matrix4x4 & matrix);
	Vector3 Add(const Vector3 & v1, const Vector3 & v2);
	Vector3 Subtract(const Vector3 & v1, const Vector3 & v2);
	Matrix4x4 Multiply(const Matrix4x4 & m1, const Matrix4x4 & m2);
	Matrix4x4 Inverse(const Matrix4x4 & m1);
	Vector3 Normalize(Vector3 v1);
	Vector3 Project(const Vector3 & v1, const Vector3 & v2);
	Vector3 ClosestPoint(const Vector3 & point, const Segment & segment);
	Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth);
	Matrix4x4 MakeAffineMatrix(const Vector3 & scale, const Vector3 & rotate, const Vector3 & translate);
	Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);
	bool IsCollision(const Sphere & s1, const Sphere & s2);
	bool IsCollision(const Sphere & s, const Plane & p);
	bool IsCollision(const Segment & segment, const Plane & plane);
	bool IsCollision(const Triangle & triangle, const Segment & segment);
	bool IsCollision(const AABB & a, const AABB & b);
	bool IsCollision(const AABB & aabb, const Sphere & sphere);
	bool IsCollision(const AABB & aabb, const Segment & segment);
	void DrawSphere(const Sphere & sphere, const Matrix4x4 & viewProjectionMatrix4x4, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawGrid(const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix);
	void DrawPlane(const Plane & plane, const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawSegment(const Segment & segment, const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawRay(const Line & ray, float length, const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawTriangle(const Triangle & triangle, const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawAABB(const AABB & aabb, const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix, uint32_t color);
	void DrawBezier(
		const Vector3 & p0, const Vector3 & p1, const Vector3 & p2,
		const Matrix4x4 & viewProjectionMatrix, const Matrix4x4 & viewportMatrix,
		uint32_t color, int segments = 32);
	void UpdateSpring(Spring & spring, Ball & ball, float deltaTime);
	void UpdateBallCircularMotion(Ball & ball, float deltaTime);
	void UpdatePendulum(Pendulum & pendulum, Ball & ball, float deltaTime);
	void UpdateConicalPendulum(Pendulum & pendulum, Ball & ball, float deltaTime);
	void UpdateBallWithPlaneCollision(Ball& ball, const Plane& plane, float deltaTime);

	void DrawBall(
		const Ball & ball,
		const Matrix4x4 & viewProjectionMatrix,
		const Matrix4x4 & viewportMatrix
	);
	void NormalizeAABB(AABB & aabb);
	Matrix4x4 MakeRotateXMatrix(float angle);
	Matrix4x4 MakeRotateYMatrix(float angle);
	Matrix4x4 MakeRotateZMatrix(float angle);

	bool isSpringActive = false;

	Vector3 project = Project(Subtract(point, segment.origin), segment.diff);
	Vector3 closestPoint = ClosestPoint(point, segment);
	Sphere pointSphere{ point, 1.0f };
	Sphere closestPointSphere{ closestPoint, 1.0f };
	Matrix4x4 viewportMatrix = MakeViewportMatrix(0, 0, 1280.0f, 720.0f, 0.0f, 1.0f);
	Matrix4x4 worldMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, rotate, translate);
	Matrix4x4 cameraMatrix = MakeAffineMatrix({ 1.0f,1.0f,1.0f }, cameraRotate, { 0.0f,0.0f,0.0f });
	Matrix4x4 viewMatrix = Inverse(cameraMatrix);
	Matrix4x4 projectionMatrix = MakePerspectiveFovMatrix(0.45f, 1.3f, 0.1f, 100.0f);
	// 制御点を用意
	Vector3 controlPoint[3] = {
		{-0.8f, 0.58f, 1.0f},
		{1.70f, 1.0f, -0.3f},
		{0.94f, -0.7f, 2.3f},
	};
	Matrix4x4 viewProjectionMatrix = Multiply(worldMatrix, Multiply(viewMatrix, projectionMatrix));
	Vector3 start = Transform(Transform(segment.origin, viewProjectionMatrix), viewportMatrix);
	Vector3 end = Transform(Transform(Add(segment.origin, segment.diff), viewProjectionMatrix), viewportMatrix);
	plane.normal = Normalize(plane.normal);

	NormalizeAABB(aabb1);
	NormalizeAABB(aabb2);

	//演算子オーバーロード

	Vector3 a{ 0.2f, 1.0f, 0.0f };
	Vector3 b{ 2.4f, 3.1f,1.2f };
	Vector3 c = a + b;
	Vector3 d = a - b;
	Vector3 e = a * -2.4f;

	Vector3 rotate1{ 0.4f, 1.3f, -0.8f };
	Matrix4x4 rotateXMatrix = MakeRotateXMatrix(rotate1.x);
	Matrix4x4 rotateYMatrix = MakeRotateYMatrix(rotate1.y);
	Matrix4x4 rotateZMatrix = MakeRotateZMatrix(rotate1.z);
	Matrix4x4 rotateMatrix = rotateXMatrix * rotateYMatrix * rotateZMatrix;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		ImGui::Begin("Window");
		ImGui::DragFloat3("CameraTranslate", &cameraTranslate.x, 0.01f);
		ImGui::DragFloat3("CameraRotate", &cameraRotate.x, 0.01f);
		/*ImGui::DragFloat3("SphereCenter", &pointSphere.center.x, 0.01f);
		ImGui::DragFloat("SphereRadius", &pointSphere.radius, 0.01f);
		ImGui::DragFloat3("planeNormal", &plane.normal.x, 0.01f);
		ImGui::DragFloat3("Segment", &segment.origin.x, 0.01f);
		ImGui::DragFloat("planeDistance", &plane.distance, 0.01f);
		ImGui::DragFloat3("AABB1max", &aabb1.max.x, 0.01f);
		ImGui::DragFloat3("AABB1min", &aabb1.min.x, 0.01f);
		ImGui::DragFloat3("controlPoint0", &controlPoint[0].x, 0.01f);
		ImGui::DragFloat3("controlPoint1", &controlPoint[1].x, 0.01f);
		ImGui::DragFloat3("controlPoint2", &controlPoint[2].x, 0.01f);
		ImGui::DragFloat3("hierarchy0", &hierarchyTranslate[0].x, 0.01f);
		ImGui::DragFloat3("hierarchy1", &hierarchyTranslate[1].x, 0.01f);
		ImGui::DragFloat3("hierarchy2", &hierarchyTranslate[2].x, 0.01f);*/
		if (ImGui::Button("Start")) {
			isSpringActive = true;
		}
		/*ImGui::Text("c:%f, %f, %f", c.x, c.y, c.z);
		ImGui::Text("d:%f, %f, %f", d.x, d.y, d.z);
		ImGui::Text("e:%f, %f, %f", e.x, e.y, e.z);
		ImGui::Text(
			"matrix:\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f\n%f, %f, %f, %f\n",
			rotateMatrix.m[0][0], rotateMatrix.m[0][1], rotateMatrix.m[0][2], rotateMatrix.m[0][3],
			rotateMatrix.m[1][0], rotateMatrix.m[1][1], rotateMatrix.m[1][2], rotateMatrix.m[1][3],
			rotateMatrix.m[2][0], rotateMatrix.m[2][1], rotateMatrix.m[2][2], rotateMatrix.m[2][3],
			rotateMatrix.m[3][0], rotateMatrix.m[3][1], rotateMatrix.m[3][2], rotateMatrix.m[3][3]
		);*/
		ImGui::End();

		NormalizeAABB(aabb1);
		NormalizeAABB(aabb2);

		worldMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, rotate, translate);
		cameraMatrix = MakeAffineMatrix({ 1.0f,1.0f,1.0f }, cameraRotate, cameraTranslate);
		viewMatrix = Inverse(cameraMatrix);
		projectionMatrix = MakePerspectiveFovMatrix(0.45f, 1.3f, 0.1f, 100.0f);
		viewProjectionMatrix = Multiply(worldMatrix, Multiply(viewMatrix, projectionMatrix));

		/*Matrix4x4 localMatrices[3];
		for (int i = 0; i < 3; ++i) {
			localMatrices[i] = MakeAffineMatrix(hierarchyScales[i], hierarchyRotate[i], hierarchyTranslate[i]);
		}*/
		//Matrix4x4 worldMatrices[3];
		//worldMatrices[0] = Multiply(worldMatrix, localMatrices[0]); // 肩
		//worldMatrices[1] = Multiply(worldMatrices[0], localMatrices[1]); // 肘
		//worldMatrices[2] = Multiply(worldMatrices[1], localMatrices[2]); // 手
		//for (int i = 0; i < 2; ++i) {
		//	// ワールド座標
		//	Vector3 p0 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[i]);
		//	Vector3 p1 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[i + 1]);
		//	// ビュー・プロジェクション変換
		//	p0 = Transform(p0, viewProjectionMatrix);
		//	p1 = Transform(p1, viewProjectionMatrix);
		//	// ビューポート変換
		//	p0 = Transform(p0, viewportMatrix);
		//	p1 = Transform(p1, viewportMatrix);
		//	// 描画
		//	Novice::DrawLine((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, WHITE);
		//}

		//float time = 0.0f;
		if (isSpringActive) {
			//UpdateSpring(spring, ball, 1.0f / 60.0f); // 毎フレーム物理更新
			//UpdateBallCircularMotion(ball, 1.0f / 60.0f);
			//UpdatePendulum(pendulum, ball, 1.0f / 60.0f);
			//time += 1.0f / 60.0f;
			//UpdateConicalPendulum(pendulum, ball, 1.0f / 60.0f);
			UpdateBallWithPlaneCollision(ball, plane, 1.0f / 60.0f);
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		/*Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y),
			static_cast<int>(end.x), static_cast<int>(end.y), WHITE);*/
		DrawGrid(viewProjectionMatrix, viewportMatrix);

		//Vector3 center1 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[0]);
		//Vector3 center2 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[1]);
		//Vector3 center3 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[2]);
		//Sphere part1 = { center1, 0.1f };
		//Sphere part2 = { center2, 0.1f };
		//Sphere part3 = { center3, 0.1f };// 半径0.1fの球体
		DrawBall(ball, viewProjectionMatrix, viewportMatrix);
		DrawPlane(plane, viewProjectionMatrix, viewportMatrix, WHITE);
		//DrawSphere(part2, viewProjectionMatrix, viewportMatrix, GREEN);
		//DrawSphere(part3, viewProjectionMatrix, viewportMatrix, BLUE);
		//for (int i = 0; i < 2; ++i) {
		//	Vector3 p0 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[i]);
		//	Vector3 p1 = Transform({ 0.0f, 0.0f, 0.0f }, worldMatrices[i + 1]);
		//	Novice::DrawLine((int)p0.x, (int)p0.y, (int)p1.x, (int)p1.y, WHITE);
		//}

		//for (int i = 0; i < 3; ++i) {
			//Sphere cpSphere{ controlPoint[i], 0.05f };
			//DrawSphere(cpSphere, viewProjectionMatrix, viewportMatrix, BLACK);
		//}
		//DrawBezier(controlPoint[0], controlPoint[1], controlPoint[2], viewProjectionMatrix, viewportMatrix, WHITE);

		//if (IsCollision(aabb1, segment)) {
			//DrawSphere(pointSphere, viewProjectionMatrix, viewportMatrix, RED);
			//DrawPlane(plane, viewProjectionMatrix, viewportMatrix, RED);
			//DrawRay(line, 2.0f, viewProjectionMatrix, viewportMatrix, RED);
			//DrawSegment(segment, viewProjectionMatrix, viewportMatrix, RED);
			//DrawTriangle(triangle, viewProjectionMatrix, viewportMatrix, RED);
			//DrawSphere(closestPointSphere, viewProjectionMatrix, viewportMatrix, RED);
			//DrawAABB(aabb1, viewProjectionMatrix, viewportMatrix, RED);
			//DrawAABB(aabb2, viewProjectionMatrix, viewportMatrix, RED);

		//} else {
			//DrawSphere(pointSphere, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawPlane(plane, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawRay(line, 2.0f, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawSegment(segment, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawTriangle(triangle, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawSphere(closestPointSphere, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawAABB(aabb1, viewProjectionMatrix, viewportMatrix, WHITE);
			//DrawAABB(aabb2, viewProjectionMatrix, viewportMatrix, WHITE);
		//}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}

Matrix4x4 Add(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result = {};

	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			result.m[i][j] = m1.m[i][j] + m2.m[i][j];
		}
	}

	return result;
}

//Vector3 Add(const Vector3& v1, const Vector3& v2) {
//	Vector3 result;
//
//	result.x = v1.x + v2.x;
//	result.y = v1.y + v2.y;
//	result.z = v1.z + v2.z;
//
//	return result;
//}

//Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
//	Vector3 result;
//
//	result.x = v1.x - v2.x;
//	result.y = v1.y - v2.y;
//	result.z = v1.z - v2.z;
//
//	return result;
//}
//
//Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2) {
//	Matrix4x4 result;
//
//	for (int row = 0; row < 4; ++row) {
//		for (int col = 0; col < 4; ++col) {
//			result.m[row][col] = 0.0f;
//			for (int k = 0; k < 4; ++k) {
//				result.m[row][col] += m1.m[row][k] * m2.m[k][col];
//			}
//		}
//	}
//
//	return result;
//}
//
//Vector3 Multiply(float scalar, const Vector3& v1) {
//	Vector3 result;
//
//	result.x = v1.x * scalar;
//	result.y = v1.y * scalar;
//	result.z = v1.z * scalar;
//
//	return result;
//}

Matrix4x4 Inverse(const Matrix4x4& m1) {
	Matrix4x4 result = {};
	float det = 0.0f;

	// 行列式を計算
	det = m1.m[0][0] * (m1.m[1][1] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[1][2] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][1]) +
		m1.m[1][3] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1])) -
		m1.m[0][1] * (m1.m[1][0] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
			m1.m[1][2] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
			m1.m[1][3] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0])) +
		m1.m[0][2] * (m1.m[1][0] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][1]) -
			m1.m[1][1] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
			m1.m[1][3] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0])) -
		m1.m[0][3] * (m1.m[1][0] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1]) -
			m1.m[1][1] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0]) +
			m1.m[1][2] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0]));

	// 逆行列を計算
	float invDet = 1.0f / det;

	result.m[0][0] = invDet * (m1.m[1][1] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[1][2] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][1]) +
		m1.m[1][3] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1]));
	result.m[0][1] = -invDet * (m1.m[0][1] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[0][2] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][1]) +
		m1.m[0][3] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1]));
	result.m[0][2] = invDet * (m1.m[0][1] * (m1.m[1][2] * m1.m[3][3] - m1.m[1][3] * m1.m[3][2]) -
		m1.m[0][2] * (m1.m[1][1] * m1.m[3][3] - m1.m[1][3] * m1.m[3][1]) +
		m1.m[0][3] * (m1.m[1][1] * m1.m[3][2] - m1.m[1][2] * m1.m[3][1]));
	result.m[0][3] = -invDet * (m1.m[0][1] * (m1.m[1][2] * m1.m[2][3] - m1.m[1][3] * m1.m[2][2]) -
		m1.m[0][2] * (m1.m[1][1] * m1.m[2][3] - m1.m[1][3] * m1.m[2][1]) +
		m1.m[0][3] * (m1.m[1][1] * m1.m[2][2] - m1.m[1][2] * m1.m[2][1]));

	result.m[1][0] = -invDet * (m1.m[1][0] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[1][2] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
		m1.m[1][3] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0]));
	result.m[1][1] = invDet * (m1.m[0][0] * (m1.m[2][2] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[0][2] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
		m1.m[0][3] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0]));
	result.m[1][2] = -invDet * (m1.m[0][0] * (m1.m[1][2] * m1.m[3][3] - m1.m[1][3] * m1.m[3][2]) -
		m1.m[0][2] * (m1.m[1][0] * m1.m[3][3] - m1.m[1][3] * m1.m[3][0]) +
		m1.m[0][3] * (m1.m[1][0] * m1.m[3][2] - m1.m[1][2] * m1.m[3][0]));
	result.m[1][3] = invDet * (m1.m[0][0] * (m1.m[1][2] * m1.m[2][3] - m1.m[1][3] * m1.m[2][2]) -
		m1.m[0][2] * (m1.m[1][0] * m1.m[2][3] - m1.m[1][3] * m1.m[2][0]) +
		m1.m[0][3] * (m1.m[1][0] * m1.m[2][2] - m1.m[1][2] * m1.m[2][0]));

	result.m[2][0] = invDet * (m1.m[1][0] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[1][1] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
		m1.m[1][3] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0]));
	result.m[2][1] = -invDet * (m1.m[0][0] * (m1.m[2][1] * m1.m[3][3] - m1.m[2][3] * m1.m[3][2]) -
		m1.m[0][1] * (m1.m[2][0] * m1.m[3][3] - m1.m[2][3] * m1.m[3][0]) +
		m1.m[0][3] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0]));
	result.m[2][2] = invDet * (m1.m[0][0] * (m1.m[1][1] * m1.m[3][3] - m1.m[1][3] * m1.m[3][1]) -
		m1.m[0][1] * (m1.m[1][0] * m1.m[3][3] - m1.m[1][3] * m1.m[3][0]) +
		m1.m[0][3] * (m1.m[1][0] * m1.m[3][1] - m1.m[1][1] * m1.m[3][0]));
	result.m[2][3] = -invDet * (m1.m[0][0] * (m1.m[1][1] * m1.m[2][3] - m1.m[1][3] * m1.m[2][1]) -
		m1.m[0][1] * (m1.m[1][0] * m1.m[2][3] - m1.m[1][3] * m1.m[2][0]) +
		m1.m[0][3] * (m1.m[1][0] * m1.m[2][1] - m1.m[1][1] * m1.m[2][0]));

	result.m[3][0] = -invDet * (m1.m[1][0] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1]) -
		m1.m[1][1] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0]) +
		m1.m[1][2] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0]));
	result.m[3][1] = invDet * (m1.m[0][0] * (m1.m[2][1] * m1.m[3][2] - m1.m[2][2] * m1.m[3][1]) -
		m1.m[0][1] * (m1.m[2][0] * m1.m[3][2] - m1.m[2][2] * m1.m[3][0]) +
		m1.m[0][2] * (m1.m[2][0] * m1.m[3][1] - m1.m[2][1] * m1.m[3][0]));
	result.m[3][2] = -invDet * (m1.m[0][0] * (m1.m[1][1] * m1.m[3][2] - m1.m[1][2] * m1.m[3][1]) -
		m1.m[0][1] * (m1.m[1][0] * m1.m[3][2] - m1.m[1][2] * m1.m[3][0]) +
		m1.m[0][2] * (m1.m[1][0] * m1.m[3][1] - m1.m[1][1] * m1.m[3][0]));
	result.m[3][3] = invDet * (m1.m[0][0] * (m1.m[1][1] * m1.m[2][2] - m1.m[1][2] * m1.m[2][1]) -
		m1.m[0][1] * (m1.m[1][0] * m1.m[2][2] - m1.m[1][2] * m1.m[2][0]) +
		m1.m[0][2] * (m1.m[1][0] * m1.m[2][1] - m1.m[1][1] * m1.m[2][0]));

	return result;
}

float Dot(const Vector3& v1, const Vector3& v2) {
	float result;

	result = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;

	return result;
}

Vector3 Normalize(Vector3 v1) {
	Vector3 result;

	result.x = v1.x / std::sqrtf(Dot(v1, v1));
	result.y = v1.y / std::sqrtf(Dot(v1, v1));
	result.z = v1.z / std::sqrtf(Dot(v1, v1));

	return result;
}

Vector3 Cross(const Vector3& v1, const Vector3& v2) {
	Vector3 result;
	result.x = v1.y * v2.z - v1.z * v2.y;
	result.y = v1.z * v2.x - v1.x * v2.z;
	result.z = v1.x * v2.y - v1.y * v2.x;
	return result;
}

Vector3 Project(const Vector3& v1, const Vector3& v2) {
	float v2LengthSq = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z;
	assert(v2LengthSq != 0.0f);
	float dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
	float t = dot / v2LengthSq;
	return { v2.x * t, v2.y * t, v2.z * t };
}

Vector3 ClosestPoint(const Vector3& point, const Segment& segment) {
	// 線分の始点と方向
	Vector3 segOrigin = segment.origin;
	Vector3 segDiff = segment.diff;

	// 始点から点へのベクトル
	Vector3 v = Subtract(point, segOrigin);

	// 線分方向ベクトルの長さの2乗
	float dLenSq = segDiff.x * segDiff.x + segDiff.y * segDiff.y + segDiff.z * segDiff.z;
	if (dLenSq == 0.0f) {
		// 長さ0の線分の場合は始点を返す
		return segOrigin;
	}

	// 内積
	float t = (v.x * segDiff.x + v.y * segDiff.y + v.z * segDiff.z) / dLenSq;

	// 0～1にクランプ
	t = std::clamp(t, 0.0f, 1.0f);

	// 最近接点
	Vector3 result;
	result.x = segOrigin.x + segDiff.x * t;
	result.y = segOrigin.y + segDiff.y * t;
	result.z = segOrigin.z + segDiff.z * t;
	return result;
}

Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
	Matrix4x4 result;

	result.m[0][0] = width / 2.0f;
	result.m[0][1] = 0.0f;
	result.m[0][2] = 0.0f;
	result.m[0][3] = 0.0f;

	result.m[1][0] = 0.0f;
	result.m[1][1] = -(height / 2.0f);
	result.m[1][2] = 0.0f;
	result.m[1][3] = 0.0f;

	result.m[2][0] = 0.0f;
	result.m[2][1] = 0.0f;
	result.m[2][2] = maxDepth - minDepth;
	result.m[2][3] = 0.0f;

	result.m[3][0] = left + width / 2.0f;
	result.m[3][1] = top + height / 2.0f;
	result.m[3][2] = minDepth;
	result.m[3][3] = 1.0f;

	return result;
}

Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {
	Matrix4x4 result = {};

	float yScale = 1.0f / std::tan(fovY / 2.0f);
	float xScale = yScale / aspectRatio;

	result.m[0][0] = xScale;
	result.m[1][1] = yScale;
	result.m[2][2] = farClip / (farClip - nearClip);
	result.m[2][3] = 1.0f;
	result.m[3][2] = -nearClip * farClip / (farClip - nearClip);

	return result;
}

Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {

	Matrix4x4 MakeRotateXMatrix;

	MakeRotateXMatrix.m[0][0] = 1.0f;
	MakeRotateXMatrix.m[0][1] = 0.0f;
	MakeRotateXMatrix.m[0][2] = 0.0f;
	MakeRotateXMatrix.m[0][3] = 0.0f;

	MakeRotateXMatrix.m[1][0] = 0.0f;
	MakeRotateXMatrix.m[1][1] = std::cos(rotate.x);
	MakeRotateXMatrix.m[1][2] = std::sin(rotate.x);
	MakeRotateXMatrix.m[1][3] = 0.0f;

	MakeRotateXMatrix.m[2][0] = 0.0f;
	MakeRotateXMatrix.m[2][1] = -std::sin(rotate.x);
	MakeRotateXMatrix.m[2][2] = std::cos(rotate.x);
	MakeRotateXMatrix.m[2][3] = 0.0f;

	MakeRotateXMatrix.m[3][0] = 0.0f;
	MakeRotateXMatrix.m[3][1] = 0.0f;
	MakeRotateXMatrix.m[3][2] = 0.0f;
	MakeRotateXMatrix.m[3][3] = 1.0f;

	Matrix4x4 MakeRotateYMatrix;

	MakeRotateYMatrix.m[0][0] = std::cos(rotate.y);
	MakeRotateYMatrix.m[0][1] = 0.0f;
	MakeRotateYMatrix.m[0][2] = -std::sin(rotate.y);
	MakeRotateYMatrix.m[0][3] = 0.0f;

	MakeRotateYMatrix.m[1][0] = 0.0f;
	MakeRotateYMatrix.m[1][1] = 1.0f;
	MakeRotateYMatrix.m[1][2] = 0.0f;
	MakeRotateYMatrix.m[1][3] = 0.0f;

	MakeRotateYMatrix.m[2][0] = std::sin(rotate.y);
	MakeRotateYMatrix.m[2][1] = 0.0f;
	MakeRotateYMatrix.m[2][2] = std::cos(rotate.y);
	MakeRotateYMatrix.m[2][3] = 0.0f;

	MakeRotateYMatrix.m[3][0] = 0.0f;
	MakeRotateYMatrix.m[3][1] = 0.0f;
	MakeRotateYMatrix.m[3][2] = 0.0f;
	MakeRotateYMatrix.m[3][3] = 1.0f;

	Matrix4x4 MakeRotateZMatrix;

	MakeRotateZMatrix.m[0][0] = std::cos(rotate.z);
	MakeRotateZMatrix.m[0][1] = std::sin(rotate.z);
	MakeRotateZMatrix.m[0][2] = 0.0f;
	MakeRotateZMatrix.m[0][3] = 0.0f;

	MakeRotateZMatrix.m[1][0] = -std::sin(rotate.z);
	MakeRotateZMatrix.m[1][1] = std::cos(rotate.z);
	MakeRotateZMatrix.m[1][2] = 0.0f;
	MakeRotateZMatrix.m[1][3] = 0.0f;

	MakeRotateZMatrix.m[2][0] = 0.0f;
	MakeRotateZMatrix.m[2][1] = 0.0f;
	MakeRotateZMatrix.m[2][2] = 1.0f;
	MakeRotateZMatrix.m[2][3] = 0.0f;

	MakeRotateZMatrix.m[3][0] = 0.0f;
	MakeRotateZMatrix.m[3][1] = 0.0f;
	MakeRotateZMatrix.m[3][2] = 0.0f;
	MakeRotateZMatrix.m[3][3] = 1.0f;

	Matrix4x4 MakeRotateXYZMatrix = Multiply(MakeRotateXMatrix, Multiply(MakeRotateYMatrix, MakeRotateZMatrix));

	Matrix4x4 result;

	result.m[0][0] = MakeRotateXYZMatrix.m[0][0] * scale.x;
	result.m[0][1] = MakeRotateXYZMatrix.m[0][1] * scale.x;
	result.m[0][2] = MakeRotateXYZMatrix.m[0][2] * scale.x;
	result.m[0][3] = 0.0f;

	result.m[1][0] = MakeRotateXYZMatrix.m[1][0] * scale.y;
	result.m[1][1] = MakeRotateXYZMatrix.m[1][1] * scale.y;
	result.m[1][2] = MakeRotateXYZMatrix.m[1][2] * scale.y;
	result.m[1][3] = 0.0f;

	result.m[2][0] = MakeRotateXYZMatrix.m[2][0] * scale.z;
	result.m[2][1] = MakeRotateXYZMatrix.m[2][1] * scale.z;
	result.m[2][2] = MakeRotateXYZMatrix.m[2][2] * scale.z;
	result.m[2][3] = 0.0f;

	result.m[3][0] = translate.x;
	result.m[3][1] = translate.y;
	result.m[3][2] = translate.z;
	result.m[3][3] = 1.0f;

	return result;
}

Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix) {
	Vector3 result;

	result.x = vector.x * matrix.m[0][0] + vector.y * matrix.m[1][0] + vector.z * matrix.m[2][0] + 1.0f * matrix.m[3][0];
	result.y = vector.x * matrix.m[0][1] + vector.y * matrix.m[1][1] + vector.z * matrix.m[2][1] + 1.0f * matrix.m[3][1];
	result.z = vector.x * matrix.m[0][2] + vector.y * matrix.m[1][2] + vector.z * matrix.m[2][2] + 1.0f * matrix.m[3][2];
	float w = vector.x * matrix.m[0][3] + vector.y * matrix.m[1][3] + vector.z * matrix.m[2][3] + 1.0f * matrix.m[3][3];


	assert(w != 0.0f);
	result.x /= w;
	result.y /= w;
	result.z /= w;

	return result;
}

bool IsCollision(const Sphere& s1, const Sphere& s2) {
	float dx = s1.center.x - s2.center.x;
	float dy = s1.center.y - s2.center.y;
	float dz = s1.center.z - s2.center.z;
	float distanceSq = dx * dx + dy * dy + dz * dz;
	float radiusSum = s1.radius + s2.radius;
	return distanceSq <= radiusSum * radiusSum;
}

bool IsCollision(const Sphere& s, const Plane& p) {
	float distance = Dot(s.center, p.normal) - p.distance;
	return distance <= s.radius;
}

bool IsCollision(const Segment& segment, const Plane& plane) {
	// まず垂直判定を行うために法線と線の内積を求める
	float dot = Dot(plane.normal, segment.diff);
	if (dot == 0.0f) {
		// 線分が平面と平行
		return false;
	}
	// tを求める
	float t = (plane.distance - Dot(segment.origin, plane.normal)) / dot;

	// tの値が0～1の範囲なら線分と平面は交差している
	return (0.0f <= t && t <= 1.0f);
}

bool IsCollision(const Triangle& triangle, const Segment& segment) {
	// 三角形の3頂点
	const Vector3& v0 = triangle.vertices[0];
	const Vector3& v1 = triangle.vertices[1];
	const Vector3& v2 = triangle.vertices[2];

	// 三角形の法線を計算
	Vector3 edge1 = Subtract(v1, v0);
	Vector3 edge2 = Subtract(v2, v0);
	Vector3 normal = Normalize(Cross(edge1, edge2));

	// 平面の方程式: normal・(P - v0) = 0
	// 線分の始点と終点
	Vector3 p0 = segment.origin;
	Vector3 p1 = Add(segment.origin, segment.diff);

	// 線分の方向
	Vector3 dir = Subtract(p1, p0);

	float denom = Dot(normal, dir);
	if (std::fabs(denom) < 1e-6f) {
		// 線分が平面と平行
		return false;
	}

	float t = Dot(normal, Subtract(v0, p0)) / denom;
	if (t < 0.0f || t > 1.0f) {
		// 交点が線分の範囲外
		return false;
	}

	// 交点を求める
	Vector3 intersect = Add(p0, Multiply(t, dir));

	// バリツェ法で三角形内か判定
	Vector3 c0 = Cross(Subtract(v1, v0), Subtract(intersect, v0));
	Vector3 c1 = Cross(Subtract(v2, v1), Subtract(intersect, v1));
	Vector3 c2 = Cross(Subtract(v0, v2), Subtract(intersect, v2));

	if (Dot(normal, c0) >= 0 && Dot(normal, c1) >= 0 && Dot(normal, c2) >= 0) {
		return true;
	}
	return false;
}

bool IsCollision(const AABB& a, const AABB& b) {
	return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
		(a.min.y <= b.max.y && a.max.y >= b.min.y) &&
		(a.min.z <= b.max.z && a.max.z >= b.min.z);
}

bool IsCollision(const AABB& aabb, const Sphere& sphere) {
	// 各軸ごとにAABB内にクランプ
	float closestX = std::clamp(sphere.center.x, aabb.min.x, aabb.max.x);
	float closestY = std::clamp(sphere.center.y, aabb.min.y, aabb.max.y);
	float closestZ = std::clamp(sphere.center.z, aabb.min.z, aabb.max.z);

	// 最近接点と球の中心の距離の2乗
	float dx = closestX - sphere.center.x;
	float dy = closestY - sphere.center.y;
	float dz = closestZ - sphere.center.z;
	float distanceSq = dx * dx + dy * dy + dz * dz;

	// 距離が半径以下なら衝突
	return distanceSq <= sphere.radius * sphere.radius;
}

bool IsCollision(const AABB& aabb, const Segment& segment) {
	// 線分の始点
	Vector3 p0 = segment.origin;
	// 線分の終点
	Vector3 p1 = Add(segment.origin, segment.diff);

	float tmin = 0.0f;
	float tmax = 1.0f;

	// 各軸ごとにスラブ判定
	for (int i = 0; i < 3; ++i) {
		float segStart, segEnd, boxMin, boxMax;
		if (i == 0) {
			segStart = p0.x; segEnd = p1.x; boxMin = aabb.min.x; boxMax = aabb.max.x;
		} else if (i == 1) {
			segStart = p0.y; segEnd = p1.y; boxMin = aabb.min.y; boxMax = aabb.max.y;
		} else {
			segStart = p0.z; segEnd = p1.z; boxMin = aabb.min.z; boxMax = aabb.max.z;
		}

		float d = segEnd - segStart;
		if (std::fabs(d) < 1e-6f) {
			// 線分がこの軸方向に平行な場合
			if (segStart < boxMin || segStart > boxMax) {
				return false;
			}
		} else {
			float ood = 1.0f / d;
			float t1 = (boxMin - segStart) * ood;
			float t2 = (boxMax - segStart) * ood;
			if (t1 > t2) std::swap(t1, t2);
			tmin = std::max<float>(tmin, t1);
			tmax = std::min<float>(tmax, t2);
			if (tmin > tmax) {
				return false;
			}
		}
	}
	return true;
}

Vector3 Perpendicular(const Vector3& vector) {
	if (vector.x != 0.0f || vector.y != 0.0f) {
		return { -vector.y, vector.x, 0.0f };
	}
	return { 0.0f, -vector.z, vector.y };
}

void DrawSphere(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	const uint32_t kSubdivision = 18;   // 分割数（緯度・経度）
	const float kLonEvery = 2.0f * 3.14159265f / kSubdivision; // 経度分割単位角（0〜2π）
	const float kLatEvery = 3.14159265f / kSubdivision;        // 緯度分割単位角（-π/2〜π/2）

	for (uint32_t latIndex = 0; latIndex < kSubdivision; ++latIndex) {
		float lat = -3.14159265f / 2.0f + kLatEvery * latIndex;           // 現在の緯度
		float nextLat = lat + kLatEvery;

		for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
			float lon = kLonEvery * lonIndex;                             // 現在の経度
			float nextLon = lon + kLonEvery;

			// ワールド座標の3点（a: 緯度×経度, b: 緯度×次経度, c: 次緯度×経度）
			Vector3 a = {
				sphere.center.x + sphere.radius * cosf(lat) * cosf(lon),
				sphere.center.y + sphere.radius * sinf(lat),
				sphere.center.z + sphere.radius * cosf(lat) * sinf(lon)
			};
			Vector3 b = {
				sphere.center.x + sphere.radius * cosf(lat) * cosf(nextLon),
				sphere.center.y + sphere.radius * sinf(lat),
				sphere.center.z + sphere.radius * cosf(lat) * sinf(nextLon)
			};
			Vector3 c = {
				sphere.center.x + sphere.radius * cosf(nextLat) * cosf(lon),
				sphere.center.y + sphere.radius * sinf(nextLat),
				sphere.center.z + sphere.radius * cosf(nextLat) * sinf(lon)
			};

			// 画面座標に変換
			Vector3 screenA = Transform(Transform(a, viewProjectionMatrix), viewportMatrix);
			Vector3 screenB = Transform(Transform(b, viewProjectionMatrix), viewportMatrix);
			Vector3 screenC = Transform(Transform(c, viewProjectionMatrix), viewportMatrix);

			// 線を描画（ab 緯度方向, ac 経度方向）
			Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenB.x, (int)screenB.y, color);
			Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenC.x, (int)screenC.y, color);
		}
	}
}

void MakePlaneBasis(const Vector3& normal, Vector3& tangent, Vector3& bitangent) {
	// Y軸とほぼ平行な場合はX軸と使う
	if (fabs(normal.y) < 0.999f) {
		tangent = Normalize(Cross({ 0.0f, 1.0f, 0.0f }, normal));
	} else {
		tangent = Normalize(Cross({ 1.0f, 0.0f, 0.0f }, normal));
	}
	bitangent = Cross(normal, tangent);
}

void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	Vector3 center = Multiply(plane.distance, plane.normal);

	// 法線に垂直な2ベクトルを作る
	Vector3 tangent, bitangent;
	MakePlaneBasis(plane.normal, tangent, bitangent);

	// 平面の4頂点を構築（中心から±方向に延ばす）
	float extent = 2.0f;
	Vector3 corners[4];
	corners[0] = Add(center, Add(Multiply(+extent, tangent), Multiply(+extent, bitangent)));
	corners[1] = Add(center, Add(Multiply(-extent, tangent), Multiply(+extent, bitangent)));
	corners[2] = Add(center, Add(Multiply(-extent, tangent), Multiply(-extent, bitangent)));
	corners[3] = Add(center, Add(Multiply(+extent, tangent), Multiply(-extent, bitangent)));

	// 描画用に変換
	for (int i = 0; i < 4; ++i) {
		corners[i] = Transform(Transform(corners[i], viewProjectionMatrix), viewportMatrix);
	}

	// 線で描画
	for (int i = 0; i < 4; ++i) {
		Vector3 start = corners[i];
		Vector3 end = corners[(i + 1) % 4];
		Novice::DrawLine((int)start.x, (int)start.y, (int)end.x, (int)end.y, color);
	}
}

//void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
//	Vector3 center = Multiply(plane.distance, plane.normal);
//	Vector3 perpendiculars[4];
//	perpendiculars[0] = Normalize(Perpendicular(plane.normal));
//	perpendiculars[1] = { -perpendiculars[0].x, -perpendiculars[0].y, -perpendiculars[0].z };
//	perpendiculars[2] = Cross(plane.normal, perpendiculars[0]);
//	perpendiculars[3] = { -perpendiculars[2].x, -perpendiculars[2].y, -perpendiculars[2].z };
//
//	Vector3 points[4];
//	for (int32_t index = 0; index < 4; ++index) {
//		Vector3 extend = Multiply(2.0f, perpendiculars[index]);
//		Vector3 point = Add(center, extend);
//		points[index] = Transform(Transform(point, viewProjectionMatrix), viewportMatrix);
//	}
//	//pointsを結んでDrawLineで矩形を描画
//	for (int32_t index = 0; index < 4; ++index) {
//		Vector3 start = points[index];
//		Vector3 end = points[(index + 1) % 4];
//		Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y),
//			static_cast<int>(end.x), static_cast<int>(end.y), color);
//	}
//
//}

void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix) {
	const float kGridHalfWidth = 2.0f; // グリッドの半幅（-2.0f〜+2.0f）
	const uint32_t kSubdivision = 10;  // 分割数（11本の線）
	const float kGridEvery = (kGridHalfWidth * 2.0f) / static_cast<float>(kSubdivision);

	// X方向の線（Zが固定でXが変わる）
	for (uint32_t xIndex = 0; xIndex <= kSubdivision; ++xIndex) {
		float x = -kGridHalfWidth + kGridEvery * xIndex;

		Vector3 worldStart = { x, 0.0f, -kGridHalfWidth };
		Vector3 worldEnd = { x, 0.0f, +kGridHalfWidth };

		Vector3 ndcStart = Transform(worldStart, viewProjectionMatrix);
		Vector3 ndcEnd = Transform(worldEnd, viewProjectionMatrix);

		Vector3 screenStart = Transform(ndcStart, viewportMatrix);
		Vector3 screenEnd = Transform(ndcEnd, viewportMatrix);

		Novice::DrawLine(static_cast<int>(screenStart.x), static_cast<int>(screenStart.y),
			static_cast<int>(screenEnd.x), static_cast<int>(screenEnd.y),
			BLACK);
	}

	// Z方向の線（Xが固定でZが変わる）
	for (uint32_t zIndex = 0; zIndex <= kSubdivision; ++zIndex) {
		float z = -kGridHalfWidth + kGridEvery * zIndex;

		Vector3 worldStart = { -kGridHalfWidth, 0.0f, z };
		Vector3 worldEnd = { +kGridHalfWidth, 0.0f, z };

		Vector3 ndcStart = Transform(worldStart, viewProjectionMatrix);
		Vector3 ndcEnd = Transform(worldEnd, viewProjectionMatrix);

		Vector3 screenStart = Transform(ndcStart, viewportMatrix);
		Vector3 screenEnd = Transform(ndcEnd, viewportMatrix);

		Novice::DrawLine(static_cast<int>(screenStart.x), static_cast<int>(screenStart.y),
			static_cast<int>(screenEnd.x), static_cast<int>(screenEnd.y),
			BLACK);
	}
}

void DrawSegment(const Segment& segment, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	Vector3 start = Transform(Transform(segment.origin, viewProjectionMatrix), viewportMatrix);
	Vector3 end = Transform(Transform(Add(segment.origin, segment.diff), viewProjectionMatrix), viewportMatrix);
	Novice::DrawLine(
		static_cast<int>(start.x), static_cast<int>(start.y),
		static_cast<int>(end.x), static_cast<int>(end.y),
		color
	);
}

void DrawRay(const Line& ray, float length, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 始点
	Vector3 start = Transform(Transform(ray.origin, viewProjectionMatrix), viewportMatrix);
	// 終点（始点 + 方向ベクトル * 長さ）
	Vector3 dir = Normalize(ray.diff);
	Vector3 endPoint3D = Add(ray.origin, Multiply(length, dir));
	Vector3 end = Transform(Transform(endPoint3D, viewProjectionMatrix), viewportMatrix);

	Novice::DrawLine(
		static_cast<int>(start.x), static_cast<int>(start.y),
		static_cast<int>(end.x), static_cast<int>(end.y),
		color
	);
}

void DrawTriangle(const Triangle& triangle, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 3頂点をワールド→ビュー→スクリーン座標へ変換
	Vector3 screenVertices[3];
	for (int i = 0; i < 3; ++i) {
		screenVertices[i] = Transform(Transform(triangle.vertices[i], viewProjectionMatrix), viewportMatrix);
	}

	// 3辺を線で描画
	for (int i = 0; i < 3; ++i) {
		const Vector3& v0 = screenVertices[i];
		const Vector3& v1 = screenVertices[(i + 1) % 3];
		Novice::DrawLine(
			static_cast<int>(v0.x), static_cast<int>(v0.y),
			static_cast<int>(v1.x), static_cast<int>(v1.y),
			color
		);
	}

}

void DrawAABB(const AABB& aabb, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 8頂点を計算
	Vector3 corners[8] = {
		{aabb.min.x, aabb.min.y, aabb.min.z},
		{aabb.max.x, aabb.min.y, aabb.min.z},
		{aabb.max.x, aabb.max.y, aabb.min.z},
		{aabb.min.x, aabb.max.y, aabb.min.z},
		{aabb.min.x, aabb.min.y, aabb.max.z},
		{aabb.max.x, aabb.min.y, aabb.max.z},
		{aabb.max.x, aabb.max.y, aabb.max.z},
		{aabb.min.x, aabb.max.y, aabb.max.z}
	};

	// 画面座標に変換
	Vector3 screen[8];
	for (int i = 0; i < 8; ++i) {
		screen[i] = Transform(Transform(corners[i], viewProjectionMatrix), viewportMatrix);
	}

	// 12本のエッジを描画
	int edge[12][2] = {
		{0,1},{1,2},{2,3},{3,0}, // 下面
		{4,5},{5,6},{6,7},{7,4}, // 上面
		{0,4},{1,5},{2,6},{3,7}  // 側面
	};
	for (int i = 0; i < 12; ++i) {
		Novice::DrawLine(
			static_cast<int>(screen[edge[i][0]].x), static_cast<int>(screen[edge[i][0]].y),
			static_cast<int>(screen[edge[i][1]].x), static_cast<int>(screen[edge[i][1]].y),
			color
		);
	}
}

void DrawBezier(
	const Vector3& p0, const Vector3& p1, const Vector3& p2,
	const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix,
	uint32_t color, int segments = 32)
{
	Vector3 prev = Transform(Transform(p0, viewProjectionMatrix), viewportMatrix);
	for (int i = 1; i <= segments; ++i) {
		float t = static_cast<float>(i) / segments;
		// 二次ベジェ曲線の式
		Vector3 point;
		point.x = (1 - t) * (1 - t) * p0.x + 2 * (1 - t) * t * p1.x + t * t * p2.x;
		point.y = (1 - t) * (1 - t) * p0.y + 2 * (1 - t) * t * p1.y + t * t * p2.y;
		point.z = (1 - t) * (1 - t) * p0.z + 2 * (1 - t) * t * p1.z + t * t * p2.z;

		Vector3 curr = Transform(Transform(point, viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(
			static_cast<int>(prev.x), static_cast<int>(prev.y),
			static_cast<int>(curr.x), static_cast<int>(curr.y),
			color
		);
		/*Sphere cpSphere0{ p0, 0.05f };
		Sphere cpSphere1{ p1, 0.05f };
		Sphere cpSphere2{ p2, 0.05f };
		DrawSphere(cpSphere0, viewProjectionMatrix, viewportMatrix, BLACK);
		DrawSphere(cpSphere1, viewProjectionMatrix, viewportMatrix, BLACK);
		DrawSphere(cpSphere2, viewProjectionMatrix, viewportMatrix, BLACK);*/
		prev = curr;
	}
}

void NormalizeAABB(AABB& aabb) {
	if (aabb.min.x > aabb.max.x) std::swap(aabb.min.x, aabb.max.x);
	if (aabb.min.y > aabb.max.y) std::swap(aabb.min.y, aabb.max.y);
	if (aabb.min.z > aabb.max.z) std::swap(aabb.min.z, aabb.max.z);
}

Matrix4x4 MakeRotateXMatrix(float angle) {
	Matrix4x4 result = {};
	float cosA = cosf(angle);
	float sinA = sinf(angle);

	result.m[0][0] = 1.0f;
	result.m[1][1] = cosA;
	result.m[1][2] = sinA;
	result.m[2][1] = -sinA;
	result.m[2][2] = cosA;
	result.m[3][3] = 1.0f;

	return result;
}

Matrix4x4 MakeRotateYMatrix(float angle) {
	Matrix4x4 result = {};
	float cosA = cosf(angle);
	float sinA = sinf(angle);

	result.m[0][0] = cosA;
	result.m[0][2] = -sinA;
	result.m[1][1] = 1.0f;
	result.m[2][0] = sinA;
	result.m[2][2] = cosA;
	result.m[3][3] = 1.0f;

	return result;
}

Matrix4x4 MakeRotateZMatrix(float angle) {
	Matrix4x4 result = {};
	float cosA = cosf(angle);
	float sinA = sinf(angle);

	result.m[0][0] = cosA;
	result.m[0][1] = sinA;
	result.m[1][0] = -sinA;
	result.m[1][1] = cosA;
	result.m[2][2] = 1.0f;
	result.m[3][3] = 1.0f;

	return result;
}

float Length(const Vector3& v) {
	return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

void UpdateSpring(Spring& spring, Ball& ball, float deltaTime) {
	// ボール→アンカー ベクトル
	Vector3 direction = ball.position - spring.anchor;
	float currentLength = Length(direction);

	// 正規化
	Vector3 normalized = Normalize(direction);

	// バネの伸び縮み量
	float stretch = currentLength - spring.naturalLength;

	// フックの法則（バネの力）
	Vector3 springForce = -spring.stiffness * stretch * normalized;

	// 減衰力（ダンパ）
	Vector3 dampingForce = -spring.dampingCoefficient * ball.velocity;

	// 合力
	Vector3 force = springForce + dampingForce;

	// 加速度 a = F / m
	Vector3 acceleration = force / ball.mass;

	// 速度・位置の更新
	ball.velocity += acceleration * deltaTime;
	ball.position += ball.velocity * deltaTime;
}

void UpdateBallCircularMotion(Ball& ball, float deltaTime) {
	static float time = 0.0f;

	// 円運動のパラメータ
	const Vector3 center = { 0.0f, 0.0f, 0.0f }; // 中心座標
	const float radius = 1.0f;                  // 半径
	const float angularSpeed = 2.0f;            // 角速度 (ラジアン/秒)

	time += deltaTime; // 経過時間更新

	ball.position.x = center.x + radius * cosf(angularSpeed * time);
	ball.position.y = center.y + radius * sinf(angularSpeed * time);
	ball.position.z = 0.0f; // XY平面上に固定
}

void UpdatePendulum(Pendulum& pendulum, Ball& ball, float deltaTime) {
	const float g = 9.8f;
	// 角加速度を計算： θ'' = -g / l * sin(θ)
	pendulum.angularAcc = -g / pendulum.length * sinf(pendulum.angle);

	// 角速度と角度を更新
	pendulum.angularVel += pendulum.angularAcc * deltaTime;
	pendulum.angle += pendulum.angularVel * deltaTime;

	// ボールの位置を更新（支点からの位置）
	ball.position.x = pendulum.origin.x + pendulum.length * sinf(pendulum.angle);
	ball.position.y = pendulum.origin.y - pendulum.length * cosf(pendulum.angle);
	ball.position.z = pendulum.origin.z;  // Zは固定
}

void DrawBall(const Ball& ball, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix) {
	const uint32_t kSubdivision = 18;
	const float kLonEvery = 2.0f * 3.14159265f / kSubdivision;
	const float kLatEvery = 3.14159265f / kSubdivision;

	for (uint32_t latIndex = 0; latIndex < kSubdivision; ++latIndex) {
		float lat = -3.14159265f / 2.0f + kLatEvery * latIndex;
		float nextLat = lat + kLatEvery;

		for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
			float lon = kLonEvery * lonIndex;
			float nextLon = lon + kLonEvery;

			// 球面上の点3つ（ワールド座標）
			Vector3 a = {
				ball.position.x + ball.radius * cosf(lat) * cosf(lon),
				ball.position.y + ball.radius * sinf(lat),
				ball.position.z + ball.radius * cosf(lat) * sinf(lon),
			};
			Vector3 b = {
				ball.position.x + ball.radius * cosf(lat) * cosf(nextLon),
				ball.position.y + ball.radius * sinf(lat),
				ball.position.z + ball.radius * cosf(lat) * sinf(nextLon),
			};
			Vector3 c = {
				ball.position.x + ball.radius * cosf(nextLat) * cosf(lon),
				ball.position.y + ball.radius * sinf(nextLat),
				ball.position.z + ball.radius * cosf(nextLat) * sinf(lon),
			};

			// 座標変換（ワールド → スクリーン）
			Vector3 screenA = Transform(Transform(a, viewProjectionMatrix), viewportMatrix);
			Vector3 screenB = Transform(Transform(b, viewProjectionMatrix), viewportMatrix);
			Vector3 screenC = Transform(Transform(c, viewProjectionMatrix), viewportMatrix);

			// 線を描画（経度線と緯度線）
			Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenB.x, (int)screenB.y, ball.color);
			Novice::DrawLine((int)screenA.x, (int)screenA.y, (int)screenC.x, (int)screenC.y, ball.color);
		}
	}
}

void UpdateConicalPendulum(Pendulum& pendulum, Ball& ball, float deltaTime) {
	const float g = 9.8f;

	// 円錐振り子における加速度の計算（単純モデル）
	// θ に対しての角加速度（近似）
	pendulum.angularAcc = -(g / pendulum.length) * sinf(pendulum.angle);

	// 角速度・角度を更新（オイラー法）
	pendulum.angularVel += pendulum.angularAcc * deltaTime;
	pendulum.angle += pendulum.angularVel * deltaTime;

	// 振り子の軌道半径（r = l * sinθ）
	float r = pendulum.length * sinf(pendulum.angle);
	float h = pendulum.length * cosf(pendulum.angle);

	// 球の位置を更新（円運動なのでXZ平面で回る）
	float omega = pendulum.angularVel;  // 近似的に ω とみなす
	ball.position.x = pendulum.origin.x + r * cosf(omega);
	ball.position.y = pendulum.origin.y - h;
	ball.position.z = pendulum.origin.z + r * sinf(omega);
}

//Vector3 Reflect(const Vector3& input, const Vector3& normal) {
//	//反射ベクトル
//	Vector3 r; 
//	r.x = input.x - 2 * (input.x * normal.x) * normal.x;
//	r.y = input.y - 2 * (input.y * normal.y) * normal.y;
//	r.z = input.z - 2 * (input.z * normal.z) * normal.z;
//
//	/*ball.velocity + ball.acceleration deltaTime;
//	ball.position + ball.velocity deltaTime;
//	if (IsCollision(Sphere{ ball.position, ball.radius), plane)) {
//	Vector3 reflected = Reflect(ball.velocity, plane.normal);
//	Vector3 project ToNormal Project(reflected, plane.normal);
//	Vector3 movingDirection = reflected projectToNormal;
//	ball.velocity projectToNormale movingDirection;
//	}*/
//
//}

void UpdateBallWithPlaneCollision(Ball& ball, const Plane& plane, float deltaTime) {
	// --- 1. 物理更新 ---
	// 速度を更新（加速度考慮）
	ball.velocity.x += ball.acceleration.x * deltaTime;
	ball.velocity.y += ball.acceleration.y * deltaTime;
	ball.velocity.z += ball.acceleration.z * deltaTime;

	// 位置を更新
	ball.position.x += ball.velocity.x * deltaTime;
	ball.position.y += ball.velocity.y * deltaTime;
	ball.position.z += ball.velocity.z * deltaTime;

	// --- 2. 衝突判定 ---
	// 球と平面の距離を求める（符号付き）
	float signedDistance =
		ball.position.x * plane.normal.x +
		ball.position.y * plane.normal.y +
		ball.position.z * plane.normal.z -
		plane.distance;

	if (fabs(signedDistance) <= ball.radius) {
		// --- 3. 衝突したので反射処理 ---

		// 反射ベクトル
		float dot = ball.velocity.x * plane.normal.x +
			ball.velocity.y * plane.normal.y +
			ball.velocity.z * plane.normal.z;

		Vector3 reflected;
		reflected.x = ball.velocity.x - 2.0f * dot * plane.normal.x;
		reflected.y = ball.velocity.y - 2.0f * dot * plane.normal.y;
		reflected.z = ball.velocity.z - 2.0f * dot * plane.normal.z;

		// 法線方向に正射影（反発の向きのみ残す）
		float projectDot = reflected.x * plane.normal.x +
			reflected.y * plane.normal.y +
			reflected.z * plane.normal.z;

		Vector3 projected;
		projected.x = plane.normal.x * projectDot;
		projected.y = plane.normal.y * projectDot;
		projected.z = plane.normal.z * projectDot;

		// 速度を法線方向のみに（反発）
		ball.velocity = projected;

		// めり込み防止：ちょっと押し出す
		float correction = ball.radius - signedDistance;
		ball.position.x += plane.normal.x * correction;
		ball.position.y += plane.normal.y * correction;
		ball.position.z += plane.normal.z * correction;
	}
}
