#include<Novice.h>
#include<imgui.h>
#include<string>

namespace {
	constexpr std::string_view WindowTitle = "MT4";
	constexpr int32_t ClientWidth = 1280;
	constexpr int32_t ClientHeight = 720;
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
	Novice::Initialize(WindowTitle.data(), ClientWidth, ClientHeight);

	char keys[256]{ 0 };
	char preKeys[256]{ 0 };

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();

		std::memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		Novice::EndFrame();

		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();

	return 0;
}
