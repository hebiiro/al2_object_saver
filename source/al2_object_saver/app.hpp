#pragma once

namespace apn::object_saver
{
	//
	// このクラスはアプリケーションです。
	//
	inline struct app_t : app_base_t, app_interface_t
	{
		//
		// プラグインの初期化処理を実行します。
		//
		virtual BOOL on_initialize_plugin(DWORD version) override
		{
			MY_TRACE_FUNC("");

			// 各種開始処理を実行します。
			debug.init();
			gdiplus.init();
			config_io.init();
			main_window.init(idd_main);

			// コンフィグをファイルから読み込みます。
			config_io.read();

			return TRUE;
		}

		//
		// プラグインの後始末処理を実行します。
		//
		virtual BOOL on_uninitialize_plugin() override
		{
			MY_TRACE_FUNC("");

			// 各種終了処理を実行します。
			main_window.exit();
			config_io.exit();
			gdiplus.exit();
			debug.exit();

			// GDI+を終了します。
			gdiplus.so.NotificationUnhook(gdiplus.hook_token);
			GdiplusShutdown(gdiplus.token);

			return TRUE;
		}

		//
		// プラグインを登録します。
		//
		virtual BOOL on_register_plugin(HOST_APP_TABLE* host) override
		{
			MY_TRACE_FUNC("");

			// レイヤー・オブジェクト・編集メニューに登録します。
			{
				//
				// メニュー項目です。
				// ※aviutl2は文字列ポインタを参照し続けるので、
				// スタティックにする必要があります。
				//
				static const struct menu_item_t {
					std::wstring name; void (*func)(EDIT_SECTION* edit);
				} menu_items[] = {
					{ version.get_name() + L"\\ファイルに保存", [](EDIT_SECTION* edit) { app_impl.save(edit); }, },
					{ version.get_name() + L"\\ファイルに保存 (シーン)", [](EDIT_SECTION* edit) { app_impl.save(edit, hive.c_mode.c_scene); }, },
					{ version.get_name() + L"\\ファイルに保存 (オブジェクト)", [](EDIT_SECTION* edit) { app_impl.save(edit, hive.c_mode.c_object); }, },
					{ version.get_name() + L"\\クリップボードにコピー", [](EDIT_SECTION* edit) { app_impl.copy(edit); }, },
					{ version.get_name() + L"\\クリップボードにコピー (シーン)", [](EDIT_SECTION* edit) { app_impl.copy(edit, hive.c_mode.c_scene); }, },
					{ version.get_name() + L"\\クリップボードにコピー (オブジェクト)", [](EDIT_SECTION* edit) { app_impl.copy(edit, hive.c_mode.c_object); }, },
				};

				// メニュー項目を走査します。
				for (const auto& menu_item : menu_items)
				{
					// メニュー項目を登録します。
					host->register_layer_menu(menu_item.name.c_str(), menu_item.func);
					host->register_object_menu(menu_item.name.c_str(), menu_item.func);
					host->register_edit_menu(menu_item.name.c_str(), menu_item.func);
				}
			}

			// メインウィンドウを登録します。
			host->register_window_client(version_base->get_name().c_str(), main_window);

			return TRUE;
		}

		//
		// ファイルに保存します。
		//
		virtual void save() override
		{
			MY_TRACE_FUNC("");

			// 編集セクションを開始します。
			editor.handle->call_edit_section([](EDIT_SECTION* edit) { app_impl.save(edit); });
		}

		//
		// クリップボードにコピーします。
		//
		virtual void copy() override
		{
			MY_TRACE_FUNC("");

			// 編集セクションを開始します。
			editor.handle->call_edit_section([](EDIT_SECTION* edit) { app_impl.copy(edit); });
		}

		//
		// ファイルに保存します。
		//
		void save(EDIT_SECTION* edit, int mode = hive.mode, BOOL flag_has_alpha = hive.flag_has_alpha)
		{
			MY_TRACE_FUNC("");

			action::save_t()(edit, mode, flag_has_alpha);
		}

		//
		// クリップボードにコピーします。
		//
		void copy(EDIT_SECTION* edit, int mode = hive.mode, BOOL flag_has_alpha = hive.flag_has_alpha)
		{
			MY_TRACE_FUNC("");

			action::copy_t()(edit, mode, flag_has_alpha);
		}
	} app_impl;
}
