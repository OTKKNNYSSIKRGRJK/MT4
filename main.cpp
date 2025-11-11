#include<Novice.h>
#include<imgui.h>
#include<string>
#include<format>
#include<vector>

#include"Src/MT3.h"
#include"Src/MT3Grid.h"
#include"Src/Line.h"

namespace {
	constexpr std::string_view WindowTitle = "MT4";
	constexpr int32_t ClientWidth = 1280;
	constexpr int32_t ClientHeight = 720;
}

namespace {
	class Quaternion {
	public:
		constexpr auto operator+(Quaternion const& other_)
			const noexcept -> Quaternion {
			return {
				x + other_.x,
				y + other_.y,
				z + other_.z,
				w + other_.w
			};
		}
		constexpr auto operator*(Quaternion const& other_)
			const noexcept -> Quaternion {
			return {
				(w * other_.x + x * other_.w) + (y * other_.z - z * other_.y),
				(w * other_.y + y * other_.w) + (z * other_.x - x * other_.z),
				(w * other_.z + z * other_.w) + (x * other_.y - y * other_.x),
				w * other_.w - (x * other_.x + y * other_.y + z * other_.z)
			};
		}
		constexpr auto operator*(float scalar_)
			const noexcept -> Quaternion {
			return {
				x * scalar_,
				y * scalar_,
				z * scalar_,
				w * scalar_
			};
		}

		//----	------	------	------	------	----//

	public:
		inline auto Norm() const noexcept
			-> float {
			return std::sqrt(x * x + y * y + z * z + w * w);
		}
		inline auto Unit() const noexcept
			-> Quaternion {
			return (*this) * (1.0f / Norm());
		}

		constexpr auto Conjugate() const noexcept
			-> Quaternion {
			return { -x, -y, -z , w };
		}
		constexpr auto Reciprocal() const noexcept
			-> Quaternion {
			return Conjugate() * (1.0f / (x * x + y * y + z * z + w * w));
		}

		inline auto RotationMatrix() const noexcept
			-> MT3::Mat4 {
			return MT3::Mat4{
				w * w + x * x - y * y - z * z,
				2.0f * (x * y + z * w),
				2.0f * (x * z - y * w),
				0.0f,

				2.0f * (x * y - z * w),
				w * w - x * x + y * y - z * z,
				2.0f * (y * z + x * w),
				0.0f,

				2.0f * (x * z + y * w),
				2.0f * (y * z - x * w),
				w * w - x * x - y * y + z * z,
				0.0f,

				0.0f, 0.0f, 0.0f, 1.0f,
			};
		}

		//----	------	------	------	------	----//

	public:
		static inline auto RotateAbout(MT3::Vec3 const& axis_, float angle_) noexcept -> Quaternion {
			float const cosHalfAngle{ std::cos(angle_ * 0.5f) };
			float const sinHalfAngle{ std::sin(angle_ * 0.5f) };
			return {
				axis_.x * sinHalfAngle,
				axis_.y * sinHalfAngle,
				axis_.z * sinHalfAngle,
				cosHalfAngle
			};
		}

		static constexpr auto Identity() noexcept -> Quaternion {
			return Quaternion{};
		}

		static constexpr auto Dot(Quaternion const& lhs_, Quaternion const& rhs_) noexcept -> float {
			return
				lhs_.x * rhs_.x +
				lhs_.y * rhs_.y +
				lhs_.z * rhs_.z +
				lhs_.w * rhs_.w;
		}

		//----	------	------	------	------	----//

	public:
		constexpr Quaternion() noexcept {}
		constexpr Quaternion(float x_, float y_, float z_, float w_) noexcept :
			x{ x_ }, y{ y_ }, z{ z_ }, w{ w_ } {
		}

	public:
		float x{ 0.0f };
		float y{ 0.0f };
		float z{ 0.0f };
		float w{ 1.0f };
	};

	class Slerp {
	public:
		inline Quaternion operator()(float t_) const noexcept {
			if (Inv_Sine_Theta_ != 0.0f) {
				return
					Q0_ * std::sin(Theta_ * (1.0f - t_)) * Inv_Sine_Theta_ +
					Q1_ * std::sin(Theta_ * t_) * Inv_Sine_Theta_;
			}
			else {
				return Q0_ * (1.0f - t_) + Q1_ * t_;
			}
		}

	public:
		constexpr Slerp() noexcept = default;
		inline Slerp(Quaternion const& q0_, Quaternion const& q1_) noexcept :
			Q0_{ q0_.Unit() }, Q1_{ q1_.Unit() } {
			float const cos_Theta{ Quaternion::Dot(Q0_, Q1_) };
			if (cos_Theta < 0.0f) {
				Q0_ = Q0_ * (-1.0f);
			}
			Theta_ = std::acos(cos_Theta);
			Inv_Sine_Theta_ = (cos_Theta != 0.0f) ? (1.0f / std::sin(Theta_)) : (0.0f);
		}

	private:
		Quaternion Q0_{};
		Quaternion Q1_{};

		float Theta_{};
		float Inv_Sine_Theta_{};
	};
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(WindowTitle.data(), ClientWidth, ClientHeight);

	ImGuiStyle& style{ ImGui::GetStyle() };
	style.SeparatorTextBorderSize = 1.0f;
	style.SeparatorTextPadding.y = 6.0f;

	char keys[256]{ 0 };
	char preKeys[256]{ 0 }; 

	MT3::Vec3 cameraRotate{ 0.6f, 0.6f, 0.0f };
	MT3::Vec3 cameraTranslate{ -5.25f, 7.0f, -7.5f };
	MT3::Mat4 camera{ MT3::Mat4::MakeSRTMatrix({ 1.0f, 1.0f, 1.0f }, cameraRotate, cameraTranslate) };
	MT3::Mat4 view{};
	MT3::Mat4::Invert(view, camera);
	MT3::Mat4 projection{ MT3::Mat4::MakePerspectiveFOV(0.45f, 1280.0f / 720.0f, 0.1f, 100.0f) };
	MT3::Mat4 viewport{ MT3::Mat4::MakeViewport(0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f) };
	MT3::Mat4 pVp{};
	MT3::Mat4::Multiply(pVp, projection, viewport);
	MT3::Mat4 vPVp{};
	MT3::Mat4::Multiply(vPVp, view, pVp);

	MT3::Grid grid{};
	grid.VPVp_ = &vPVp;

	MT3::Vec3 axis0{ 0.71f, 0.71f, 0.0f };
	float angle0{ 0.3f };
	MT3::Vec3 axis1{ 0.71f, 0.0f, 0.71f };
	float angle1{ 3.141592f };
	Quaternion rot0{ Quaternion::RotateAbout(axis0, angle0) };
	Quaternion rot1{ Quaternion::RotateAbout(axis1, angle1) };
	Slerp slerp{ rot0, rot1 };
	std::vector<float> testData{ 0.0f, 0.3f, 0.5f, 0.7f, 1.0f };
	std::vector<Quaternion> testResults{};
	std::vector<std::string> testResultLabels{};
	for (float t : testData) {
		testResults.emplace_back(slerp(t));
		testResultLabels.emplace_back(std::format("t = {}", t));
	}

	float slerpT{ 0.0f };
	Quaternion rotCur{ slerp(slerpT) };

	MT3::LineSegmentIndicator seg{};
	seg.Origin = { 0.0f, 0.0f, 0.0f };
	Quaternion diff{ 1.0f, 0.0f, 0.0f, 0.0f };
	Quaternion rotatedDiff{ rotCur * diff * rotCur.Reciprocal() };
	seg.Diff = { &rotatedDiff.x };

	int changeFlag{ 0 };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		ImGui::Begin("Slerp");
		{
			ImGui::Text("axis0 = (0.71, 0.71, 0.0), angle0 = 0.3");
			ImGui::Text("axis1 = (0.71, 0.0, 0.71), angle1 = 3.141592");
			ImGui::Separator();
			for (int i{ 0 }; i < testResults.size(); ++i) {
				ImGui::PushID(i);
				ImGui::DragFloat4(testResultLabels[i].data(), &testResults[i].x, 0.0f);
				ImGui::PopID();
			}

			ImGui::SeparatorText("");

			changeFlag = 0;
			changeFlag |= !!ImGui::DragFloat3("Axis0", &axis0.x, 0.01f);
			changeFlag |= !!ImGui::DragFloat("Angle0", &angle0, 0.01f);
			if (changeFlag & 1) { rot0 = Quaternion::RotateAbout(axis0, angle0); }

			changeFlag <<= 1;
			changeFlag |= !!ImGui::DragFloat3("Axis1", &axis1.x, 0.01f);
			changeFlag |= !!ImGui::DragFloat("Angle1", &angle1, 0.01f);
			if (changeFlag & 1) { rot1 = Quaternion::RotateAbout(axis1, angle1); }

			if (changeFlag) { slerp = Slerp(rot0, rot1); }

			changeFlag <<= 1;
			changeFlag |= !!ImGui::DragFloat3("Diff (before rotation)", &diff.x, 0.01f);
			changeFlag |= !!ImGui::DragFloat("t", &slerpT, 0.01f, 0.0f, 1.0f);

			if (changeFlag) {
				rotCur = slerp(slerpT);
				rotatedDiff = { rotCur * diff * rotCur.Reciprocal() };
				seg.Diff = { &rotatedDiff.x };
			}

			ImGui::Separator();
			ImGui::DragFloat3("Diff", seg.Diff(), 0.0f);
		}
		ImGui::End();

		grid.Draw();
		seg.Draw(vPVp);

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();

	return 0;
}