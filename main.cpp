#include<Novice.h>
#include<string>
#include<format>
#include<imgui.h>

#include"Src/MT3.h"

namespace {
	constexpr std::string_view WindowTitle = "MT4";
	constexpr int32_t ClientWidth = 1280;
	constexpr int32_t ClientHeight = 720;
}

namespace {
	MT3::Mat4 RotateAround(MT3::Vec3 const& axis_, float theta_) {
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
	
	MT3::Vec3 axis{ 1.0f, 1.0f, 1.0f };
	axis = axis.Unit();
	float angle{ 0.44f };
	auto rotateMatrix{ RotateAround(axis, angle) };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		ImGui::Begin("RotateAround");
		{
			static int flag_ValuesChanged{ 0 };

			ImGui::SeparatorText("Input");
			if (ImGui::DragFloat3("Axis", axis(), 0.01f)) {
				axis = axis.Unit();
				flag_ValuesChanged = 1;
			}
			if (ImGui::DragFloat("Angle", &angle, 0.01f)) {
				flag_ValuesChanged = 1;
			}

			if (flag_ValuesChanged) {
				rotateMatrix = RotateAround(axis, angle);
			}

			ImGui::SeparatorText("Output");
			for (int i_Row{ 0 }; i_Row < 4; ++i_Row) {
				ImGui::Text(
					"%6.3f %6.3f %6.3f %6.3f",
					rotateMatrix[i_Row][0],
					rotateMatrix[i_Row][1],
					rotateMatrix[i_Row][2],
					rotateMatrix[i_Row][3]
				);
			}

			flag_ValuesChanged = 0;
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
