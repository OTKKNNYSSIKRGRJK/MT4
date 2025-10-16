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
	MT3::Mat4 RotateFromTo(MT3::Vec3 const& dir_From_, MT3::Vec3 const& dir_To_) {
		MT3::Vec3 axis{ MT3::Vec3::Cross(dir_From_, dir_To_) };
		float const cosTheta{ MT3::Vec3::Dot(dir_From_, dir_To_) };
		float const sinTheta{ axis.Norm() };
		if (sinTheta) {
			axis = axis.Unit();
		}
		// For reasons of expediency
		else {
			if (dir_From_.x) {
				axis = MT3::Vec3{ dir_From_.y, -dir_From_.x, 0.0f }.Unit();
			}
			else if (dir_From_.y) {
				axis = MT3::Vec3{ 0.0f, dir_From_.z, -dir_From_.y }.Unit();
			}
			else {
				axis = MT3::Vec3{ 1.0f, 0.0f, 0.0f };
			}
		}

		return {
			axis.x * axis.x * (1.0f - cosTheta) + cosTheta,
			axis.x * axis.y * (1.0f - cosTheta) + axis.z * sinTheta,
			axis.x * axis.z * (1.0f - cosTheta) - axis.y * sinTheta,
			0.0f,

			axis.y * axis.x * (1.0f - cosTheta) - axis.z * sinTheta,
			axis.y * axis.y * (1.0f - cosTheta) + cosTheta,
			axis.y * axis.z * (1.0f - cosTheta) + axis.x * sinTheta,
			0.0f,

			axis.z * axis.x * (1.0f - cosTheta) + axis.y * sinTheta,
			axis.z * axis.y * (1.0f - cosTheta) - axis.x * sinTheta,
			axis.z * axis.z * (1.0f - cosTheta) + cosTheta,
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

	struct {
		MT3::Vec3 Direction_From;
		MT3::Vec3 Direction_To;
		MT3::Mat4 RotationMatrix;
	} data[3]{};

	data[0].Direction_From = MT3::Vec3{ 1.0f, 0.0f, 0.0f }.Unit();
	data[0].Direction_To = -data[0].Direction_From;
	data[1].Direction_From = MT3::Vec3{ 1.0f, 0.7f, 0.5f }.Unit();
	data[1].Direction_To = -data[1].Direction_From;
	data[2].Direction_From = MT3::Vec3{ -0.6f, 0.9f, 0.2f }.Unit();
	data[2].Direction_To = MT3::Vec3{ 0.4f, 0.7f, -0.5f }.Unit();
	for (int i = 0; i < 3; ++i) {
		data[i].RotationMatrix = RotateFromTo(data[i].Direction_From, data[i].Direction_To);
	}

	auto printMatrix =
		[](MT3::Mat4 const& mat_) -> void {
			ImGui::BeginGroup();
			for (int i_Row{ 0 }; i_Row < 4; ++i_Row) {
				ImGui::Text(
					"%6.3f %6.3f %6.3f %6.3f",
					mat_[i_Row][0],
					mat_[i_Row][1],
					mat_[i_Row][2],
					mat_[i_Row][3]
				);
			}
			ImGui::EndGroup();
		};

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		ImGui::Begin("RotateFromTo");
		{
			ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { style.ItemSpacing.x + 20.0f, style.ItemSpacing.y });
			ImGui::PushItemWidth(200.0f);

			ImGui::PushID("#0");
			ImGui::BeginGroup();
			ImGui::DragFloat3("From", data[0].Direction_From(), 0.0f);
			ImGui::DragFloat3("To", data[0].Direction_To(), 0.0f);
			ImGui::EndGroup();
			ImGui::SameLine();
			printMatrix(data[0].RotationMatrix);
			ImGui::PopID();

			ImGui::SeparatorText("");

			ImGui::PushID("#1");
			ImGui::BeginGroup();
			if (ImGui::DragFloat3("From", data[1].Direction_From(), 0.01f)) {
				data[1].Direction_From = data[1].Direction_From.Unit();
				data[1].Direction_To = -data[1].Direction_From;
				data[1].RotationMatrix = RotateFromTo(data[1].Direction_From, data[1].Direction_To);
			}
			ImGui::DragFloat3("To", data[1].Direction_To(), 0.0f);
			ImGui::EndGroup();
			ImGui::SameLine();
			printMatrix(data[1].RotationMatrix);
			ImGui::PopID();

			ImGui::SeparatorText("");

			ImGui::PushID("#2");
			ImGui::BeginGroup();
			if (ImGui::DragFloat3("From", data[2].Direction_From(), 0.01f)) {
				data[2].Direction_From = data[2].Direction_From.Unit();
				data[2].RotationMatrix = RotateFromTo(data[2].Direction_From, data[2].Direction_To);
			}
			if (ImGui::DragFloat3("To", data[2].Direction_To(), 0.01f)) {
				data[2].Direction_To = data[2].Direction_To.Unit();
				data[2].RotationMatrix = RotateFromTo(data[2].Direction_From, data[2].Direction_To);
			}
			ImGui::EndGroup();
			ImGui::SameLine();
			printMatrix(data[2].RotationMatrix);
			ImGui::PopID();

			ImGui::PopItemWidth();
			ImGui::PopStyleVar();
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
