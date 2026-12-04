#pragma once

namespace apn::object_saver
{
	//
	// このクラスはメインウィンドウです。
	//
	inline struct main_window_t : my::layout::Window<config_dialog_base_t>
	{
		//
		// コンフィグでコントロールを更新します。
		//
		virtual BOOL on_to_ui() override
		{
			MY_TRACE_FUNC("");

			set_combobox_index(idc_mode, hive.mode);
			set_check(idc_flag_has_alpha, hive.flag_has_alpha);
			set_int(idc_quality, hive.quality);

			return TRUE;
		}

		//
		// コントロールでコンフィグを更新します。
		//
		virtual BOOL on_from_ui() override
		{
			MY_TRACE_FUNC("");

			get_combobox_index(idc_mode, hive.mode);
			get_check(idc_flag_has_alpha, hive.flag_has_alpha);
			get_int(idc_quality, hive.quality);

			return TRUE;
		}

		//
		// WM_INITDIALOGを処理します。
		//
		virtual void on_init_dialog() override
		{
			MY_TRACE_FUNC("");

			init_combobox(idc_mode,
				_T("シーン"),
				_T("オブジェクト"));
		}

		//
		// WM_COMMANDを処理します。
		//
		virtual void on_command(UINT code, UINT control_id, HWND control) override
		{
			switch (control_id)
			{
			// ボタン
			case idc_save: app->save(); break;
			case idc_copy: app->copy(); break;

			// チェックボックス
			case idc_flag_has_alpha: from_ui(); break;

			// エディットボックス
			case idc_quality: if (code == EN_CHANGE) from_ui(); break;

			// コンボボックス
			case idc_mode: if (code == CBN_SELCHANGE) from_ui(); break;
			}
		}

		//
		// WM_NOTIFYを処理します。
		//
		virtual void on_notify(NMHDR* nmhdr) override
		{
			switch(nmhdr->code)
			{
			case UDN_DELTAPOS:
				{
					auto nm = (NMUPDOWN*)nmhdr;
					auto edit_id = (UINT)nmhdr->idFrom - 1;

					switch (edit_id)
					{
					case idc_quality:
						{
							auto value = get_int(edit_id);
							value += (nm->iDelta > 0) ? -10 : +10;
							value = std::clamp(value, 0, +100);
							set_int(edit_id, value);
							break;
						}
					}

					break;
				}
			}
		}

		//
		// ウィンドウプロシージャです。
		//
		virtual LRESULT on_wnd_proc(HWND hwnd, UINT message, WPARAM w_param, LPARAM l_param) override
		{
			switch (message)
			{
			case hive.c_message.c_error:
				{
					// エラーを取得します。
					std::unique_ptr<std::wstring> error((std::wstring*)l_param);

					// メッセージボックスを表示します。
					hive.message_box(*error);

					break;
				}
			}

			return __super::on_wnd_proc(hwnd, message, w_param, l_param);
		}
	} main_window;
}
