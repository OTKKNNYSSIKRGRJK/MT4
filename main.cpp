#include<Novice.h>
#include<imgui.h>
#include<string>

#include"Src/MT3.h"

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

	MT3::Mat4 RotateAbout(MT3::Vec3 const& axis_, float theta_) {
		float const cosTheta{ std::cos(theta_) };
		float const sinTheta{ std::sin(theta_) };
		return {
			axis_.x * axis_.x * (1.0f - cosTheta) + cosTheta,
			axis_.x * axis_.y * (1.0f - cosTheta) + axis_.z * sinTheta,
			axis_.x * axis_.z * (1.0f - cosTheta) - axis_.y * sinTheta,
			0.0f,

			axis_.y * axis_.x * (1.0f - cosTheta) - axis_.z * sinTheta,
			axis_.y * axis_.y * (1.0f - cosTheta) + cosTheta,
			axis_.y * axis_.z * (1.0f - cosTheta) + axis_.x * sinTheta,
			0.0f,

			axis_.z * axis_.x * (1.0f - cosTheta) + axis_.y * sinTheta,
			axis_.z * axis_.y * (1.0f - cosTheta) - axis_.x * sinTheta,
			axis_.z * axis_.z * (1.0f - cosTheta) + cosTheta,
			0.0f,

			0.0f, 0.0f, 0.0f, 1.0f,
		};
	}
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(WindowTitle.data(), ClientWidth, ClientHeight);

	ImGuiStyle& style{ ImGui::GetStyle() };
	style.SeparatorTextBorderSize = 1.0f;
	style.SeparatorTextPadding.y = 6.0f;

	char keys[256]{ 0 };
	char preKeys[256]{ 0 };

	Quaternion rotQ{};
	MT3::Mat4 rotM{};
	MT3::Vec3 axis{ 1.0f, 0.4f, -0.2f };
	axis = axis.Unit();
	float angle{ 0.45f };
	MT3::Vec3 point{ 2.1f, -0.9f, 1.3f };

	rotQ = Quaternion::RotateAbout(axis, angle);
	rotM = rotQ.RotationMatrix();
	Quaternion rotByQ{ rotQ * Quaternion{ point.x, point.y, point.z, 0.0f } * rotQ.Reciprocal() };
	MT3::Vec3 rotByM{ point * rotM };

	int changeFlag{ 0 };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		ImGui::Begin("Quaternion");
		{
			changeFlag = 0;
			ImGui::Text("Axis");
			if (ImGui::DragFloat3("##Axis", axis(), 0.01f)) {
				axis = axis.Unit();
				changeFlag |= 1;
			}
			ImGui::Text("Angle");
			if (ImGui::DragFloat("##Angle", &angle, 0.01f)) {
				changeFlag |= 2;
			}
			if (changeFlag & 3) {
				rotQ = Quaternion::RotateAbout(axis, angle);
				rotM = RotateAbout(axis, angle);
			}
			ImGui::NewLine();
			ImGui::BeginChild(
				ImGui::GetID("Rotation"),
				ImVec2{},
				ImGuiChildFlags_AutoResizeX |
				ImGuiChildFlags_AutoResizeY |
				ImGuiChildFlags_Border
			);
			ImGui::Text("Rotation Quaternion");
			ImGui::DragFloat4("##RotQ", &rotQ.x, 0.0f);
			ImGui::Text("Rotation Matrix");
			ImGui::DragFloat4("##RotM0", rotM[0], 0.0f);
			ImGui::DragFloat4("##RotM1", rotM[1], 0.0f);
			ImGui::DragFloat4("##RotM2", rotM[2], 0.0f);
			ImGui::DragFloat4("##RotM3", rotM[3], 0.0f);
			ImGui::EndChild();
			ImGui::NewLine();
			ImGui::Text("Point");
			if (ImGui::DragFloat3("##Point", point(), 0.01f)) {
				changeFlag |= 4;
			}
			if (changeFlag) {
				rotByQ = rotQ * Quaternion{ point.x, point.y, point.z, 0.0f } *rotQ.Reciprocal();
				rotByM = point * rotM;
			}
			ImGui::NewLine();
			ImGui::BeginChild(
				ImGui::GetID("Result"),
				ImVec2{},
				ImGuiChildFlags_AutoResizeX |
				ImGuiChildFlags_AutoResizeY |
				ImGuiChildFlags_Border
			);
			ImGui::Text("Rotated by Quaternion");
			ImGui::DragFloat3("##RotByQ", &rotByQ.x, 0.0f);
			ImGui::Text("Rotated by Matrix");
			ImGui::DragFloat3("##RotByM", &rotByM.x, 0.0f);
			ImGui::EndChild();
		}
		ImGui::End();

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();

	return 0;
}