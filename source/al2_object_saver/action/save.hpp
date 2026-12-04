#pragma once

namespace apn::object_saver::action
{
	//
	// このクラスは画像をファイルに保存します。
	//
	struct save_t
	{
		//
		// ファイル選択ダイアログを表示します。
		//
		inline static std::wstring browse()
		{
			// バッファを確保します。
			auto file_name = std::make_unique<wchar_t[]>(MAX_PATH);

			// ファイル選択ダイアログ用の構造体を設定します。
			OPENFILENAMEW ofn = { sizeof(ofn) };
			ofn.hwndOwner = hive.plugin_window;
			ofn.Flags = OFN_OVERWRITEPROMPT;
			ofn.lpstrTitle = L"保存ファイルとフォーマットを選択";
			ofn.lpstrFile = file_name.get();
			ofn.nMaxFile = MAX_PATH;
			ofn.lpstrFilter =
				L"PNG / BMP / JPG / GIF / TIFF File\0"
				L"*.png;*.bmp;*.jpg;*.jpeg;*.gif;*.tif;*.tiff\0"
				L"all file (*.*)\0"
				L"*.*\0";
			ofn.lpstrDefExt = L"png";

			// ファイル選択ダイアログを表示します。
			if (!::GetSaveFileNameW(&ofn)) return {};

			// ファイル名を返します。
			return file_name.get();
		}

		//
		// 画像をファイルに保存します。
		//
		BOOL operator()(EDIT_SECTION* edit, int mode, BOOL flag_has_alpha)
		{
			MY_TRACE_FUNC("");

			// 画像をファイルに保存します。
			return operator()(edit, mode, flag_has_alpha, browse());
		}

		//
		// 画像をファイルに保存します。
		//
		BOOL operator()(EDIT_SECTION* edit, int mode, BOOL flag_has_alpha, const std::wstring& file_name)
		{
			MY_TRACE_FUNC("");

			//
			// このクラスはパラメータです。
			//
			struct param_t {
				int mode;
				BOOL flag_has_alpha;
				std::wstring file_name;
				encoder_t encoder;
			};

			// パラメータを作成します。
			auto p = std::make_unique<param_t>(mode, flag_has_alpha, file_name);

			// 出力先パスを取得します。
			auto path = std::filesystem::path(p->file_name);

			// 出力先パスが無効の場合は何もしません。
			if (path.empty()) return FALSE;

			// 出力先パスのフォルダを作成します。
			std::filesystem::create_directories(path.parent_path());

			// 出力拡張子を取得します。
			auto extension = my::to_lower(path.extension());

			// エンコーダを初期化します。
			p->encoder.init(extension);

			// エンコーダが無効の場合は
			if (!p->encoder)
			{
				// エラーメッセージを表示してFALSEを返します。
				return error(L"拡張子が無効です"), FALSE;
			}

			//
			// この関数は映像データをファイルに保存します。
			//
			constexpr auto save_to_file = [](void* param, int frame, const void* buffer, int width, int height, int pitch)
			{
				// パラメータを取得します。
				auto p = std::unique_ptr<param_t>((param_t*)param);

				// 映像データからビットマップを作成します。
				auto bitmap_wrapper = create_bitmap_wrapper(buffer, width, height, pitch, p->flag_has_alpha);

				// ビットマップを出力先パスに保存します。
				auto status = p->encoder.save(p->file_name, bitmap_wrapper->bitmap.get());

				// 保存に失敗した場合は
				if (status != S_OK)
				{
					// エラーメッセージを表示します。
					error(L"ファイルの保存に失敗しました");
				}
			};

			switch (p->mode)
			{
			case hive.c_mode.c_scene:
				{
					// シーンをレンダリングします。
					return editor.handle->rendering_scene_video(edit->info->frame, p.release(), save_to_file);
				}
			case hive.c_mode.c_object:
				{
					// 単一の対象オブジェクトを取得します。
					auto object = get_single_target_object(edit);
					if (!object) return FALSE;

					// オブジェクトをレンダリングします。
					return editor.handle->rendering_object_video(object, edit->info->frame, TRUE, p.release(), save_to_file);
				}
			}

			return TRUE;
		}
	};
}
