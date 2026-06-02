#pragma once
#include <iostream>
#include <vector>

namespace Config {
	namespace Visual {
		namespace ESP {
			inline auto enabled = false;
			inline auto name = false;
			inline auto sleep = false;
			inline auto hp = false;
		    inline float color_sleep[4] = { 1.f, 1.f, 1.f, 1.f };
			inline float color_online [4] = { 1.f, 1.f, 1.f, 1.f };
		}
	}
	namespace World {
		namespace GunSettings {
			inline auto NoRecoil = true;
		}
	}
}