#pragma once

namespace apn::object_saver
{
	//
	// このクラスは他クラスから共通して使用される変数を保持します。
	//
	inline struct hive_t : hive_base_t
	{
		//
		// このクラスはメッセージです。
		//
		inline static constexpr struct message_t {
			inline static constexpr UINT c_error = WM_APP + 2026;
		} c_message;

		//
		// このクラスはモードです。
		//
		inline static constexpr struct mode_t {
			inline static constexpr int c_scene = 0;
			inline static constexpr int c_object = 1;
			inline static constexpr int c_layer = 2;
			inline static constexpr int c_max_size = 3;
			inline static constexpr my::Label labels[] = {
				{ c_scene, L"scene" },
				{ c_object, L"object" },
				{ c_layer, L"layer" },
			};
		} c_mode;

		//
		// モードです。
		//
		int mode = c_mode.c_scene;

		//
		// TRUEの場合はアルファありになります。
		//
		BOOL flag_has_alpha = TRUE;

		//
		// 主にjpegの品質です。
		//
		int quality = 90;
	} hive;
}
