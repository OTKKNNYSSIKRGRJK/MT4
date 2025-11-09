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

		//----	------	------	------	------	----//

	public:
		static inline auto RotateAbout(float const axis_[3], float angle_) noexcept -> Quaternion {
			float const cosHalfAngle{ std::cos(angle_ * 0.5f) };
			float const sinHalfAngle{ std::sin(angle_ * 0.5f) };
			return {
				axis_[0] * sinHalfAngle,
				axis_[1] * sinHalfAngle,
				axis_[2] * sinHalfAngle,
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
			x{ x_ }, y{ y_ }, z{ z_ }, w{ w_ } {}

	public:
		float x{ 0.0f };
		float y{ 0.0f };
		float z{ 0.0f };
		float w{ 1.0f };
	};
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(WindowTitle.data(), ClientWidth, ClientHeight);

	ImGuiStyle& style{ ImGui::GetStyle() };
	style.SeparatorTextBorderSize = 1.0f;
	style.SeparatorTextPadding.y = 6.0f;

	char keys[256]{ 0 };
	char preKeys[256]{ 0 };

	Quaternion q1{ 2.0f, 3.0f, 4.0f, 1.0f };
	Quaternion q2{ 1.0f, 3.0f, 5.0f, 2.0f };
	Quaternion qI{ Quaternion::Identity() };
	Quaternion conj_Q1{ q1.Conjugate() };
	Quaternion inv_Q1{ q1.Reciprocal() };
	Quaternion unit_Q1{ q1.Unit() };
	Quaternion q1Q2{ q1 * q2 };
	Quaternion q2Q1{ q2 * q1 };
	float norm_Q1{ q1.Norm() };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		ImGui::Begin("Quaternion");
		{
			ImGui::BeginTable("Quaternion", 2);
			ImGui::TableSetupColumn(nullptr, ImGuiTableFlags_None, 0.5f);
			ImGui::TableSetupColumn(nullptr, ImGuiTableFlags_None, 0.5f);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("Identity");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", qI.x, qI.y, qI.z, qI.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("Conjugation of q1");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", conj_Q1.x, conj_Q1.y, conj_Q1.z, conj_Q1.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("Inverse of q1");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", inv_Q1.x, inv_Q1.y, inv_Q1.z, inv_Q1.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("Normalized q1");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", unit_Q1.x, unit_Q1.y, unit_Q1.z, unit_Q1.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("q1q2");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", q1Q2.x, q1Q2.y, q1Q2.z, q1Q2.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("q2q1");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("(%.3f, %.3f, %.3f, %.3f)", q2Q1.x, q2Q1.y, q2Q1.z, q2Q1.w);
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::Text("Norm of q1");
			ImGui::TableSetColumnIndex(1);
			ImGui::Text("%.3f", norm_Q1);
			ImGui::EndTable();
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