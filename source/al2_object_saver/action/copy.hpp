#pragma once

namespace apn::object_saver::action
{
	//
	// このクラスは画像をクリップボードにコピーします。
	//
	inline struct copy_t
	{
		//
		// PNGのクリップボードフォーマットです。
		//
		inline static const UINT CF_PNG = ::RegisterClipboardFormatW(L"PNG");

		//
		// 指定された形式でクリップボードデータをセットします。
		//
		inline static BOOL set_clipboard_data(
			const void* buffer, int width, int height, int pitch,
			BOOL flag_has_alpha, const CLSID* clsid, UINT clipboard_format, ULONG nb_skip_bytes)
		{
			// ストリームを作成します。
			ComPtr<IStream> stream;
			auto hr = ::CreateStreamOnHGlobal(nullptr, FALSE, &stream);
			if (!stream) return error(L"ストリームの作成に失敗しました"), FALSE;

			// 映像データをストリームに書き込みます。
			{
				// 映像データからビットマップを作成します。
				auto bitmap_wrapper = create_bitmap_wrapper(buffer, width, height, pitch, flag_has_alpha);

				// ビットマップをストリームに書き込みます。
				auto status = bitmap_wrapper->bitmap->Save(stream.Get(), clsid);

				// 書き込みに失敗した場合は
				if (status != S_OK)
				{
					// エラーメッセージを表示してFALSEを返します。
					return error(L"ストリームへの書き込みに失敗しました"), FALSE;
				}
			}

			// 先頭を読み飛ばす場合は
			if (nb_skip_bytes)
			{
				// 末尾のシーク位置を取得します。
				auto end = ULARGE_INTEGER {};
				auto hr = stream->Seek({}, STREAM_SEEK_END, &end);

				// バッファを確保します。
				std::vector<BYTE> buffer(end.QuadPart);

				// 先頭にシークします。
				hr = stream->Seek({}, STREAM_SEEK_SET, nullptr);

				// 先頭から全て読み込みます。
				hr = stream->Read(buffer.data(), (ULONG)end.QuadPart, nullptr);

				// 先頭にシークします。
				hr = stream->Seek({}, STREAM_SEEK_SET, nullptr);

				// ファイルヘッダーを除いた部分を先頭から書き込みます。
				hr = stream->Write(buffer.data() + nb_skip_bytes, (ULONG)end.QuadPart - nb_skip_bytes, nullptr);

				// ファイルサイズを変更します。
				hr = stream->SetSize({ (ULONG)end.QuadPart - nb_skip_bytes });
			}

			// グローバルメモリを取得します。
			auto handle = HGLOBAL {};
			hr = ::GetHGlobalFromStream(stream.Get(), &handle);
			if (!handle) return error(L"グローバルメモリの取得に失敗しました"), FALSE;

			// クリップボードにセットします。
			if (!::SetClipboardData(clipboard_format, handle))
			{
				// 失敗した場合は
				// グローバルメモリのハンドルを解放します。
				::GlobalFree(handle);

				// エラーメッセージを表示してFALSEを返します。
				return error(L"クリップボードにアクセスできませんでした"), FALSE;
			}

			return TRUE;
		}

		//
		// 画像をクリップボードにコピーします。
		//
		BOOL operator()(EDIT_SECTION* edit, int mode, BOOL flag_has_alpha)
		{
			MY_TRACE_FUNC("");

			//
			// このクラスはパラメータです。
			//
			struct param_t {
				int mode;
				BOOL flag_has_alpha;
			};

			// パラメータを作成します。
			auto p = std::make_unique<param_t>(mode, flag_has_alpha);

			//
			// この関数は映像データをクリップボードにコピーします。
			//
			constexpr auto copy_to_clipboard = [](void* param, int frame, const void* buffer, int width, int height, int pitch)
			{
				// パラメータを取得します。
				auto p = std::unique_ptr<param_t>((param_t*)param);

				// クリップボードを開きます。
				struct clipboard_locker_t {
					clipboard_locker_t(HWND hwnd = nullptr) {
						::OpenClipboard(hwnd);
					}
					~clipboard_locker_t() {
						::CloseClipboard();
					}
				} clipboard_locker;

				// クリップボードを空にします。
				if (!::EmptyClipboard()) return (void)error(L"クリップボードの消去に失敗しました");

				// DIB形式でクリップボードにコピーします。
				if (!set_clipboard_data(buffer, width, height, pitch,
					p->flag_has_alpha, &__uuidof(encoder_t::k_bmp), CF_DIB, 14)) return;

				// PNG形式でクリップボードにコピーします。
				if (!set_clipboard_data(buffer, width, height, pitch,
					p->flag_has_alpha, &__uuidof(encoder_t::k_png), CF_PNG, 0)) return;

				// CF_DIBV5形式でクリップボードにコピーします。
				{
					// ビットマップヘッダーのバイト数を算出します。
					auto nb_header_bytes = sizeof(BITMAPV5HEADER);

					// 映像データのバイト数を算出します。
					auto nb_image_bytes = width * height * 4;

					// グローバルメモリを確保します。
					auto handle = ::GlobalAlloc(GMEM_MOVEABLE, nb_header_bytes + nb_image_bytes);
					if (!handle) return;

					// グローバルメモリのポインタを取得します。
					auto header = (BITMAPV5HEADER*)::GlobalLock(handle);

					// ビットマップヘッダーを構築します。
					*header = {
						.bV5Size = (DWORD)nb_header_bytes,
						.bV5Width = width,
						.bV5Height = -height,
						.bV5Planes = 1,
						.bV5BitCount = 32,
						.bV5Compression = BI_BITFIELDS,
						.bV5SizeImage = (DWORD)nb_image_bytes,
						.bV5CSType    = LCS_sRGB,
						.bV5Intent    = LCS_GM_IMAGES,
					};

					// ビットマップイメージを構築します。
					memcpy(&header[1], buffer, nb_image_bytes);

					// グローバルメモリのポインタを解放します。
					::GlobalUnlock(handle);

					// クリップボードにセットします。
					if (!::SetClipboardData(CF_DIBV5, handle))
					{
						// 失敗した場合は
						// グローバルメモリのハンドルを解放します。
						::GlobalFree(handle);

						// エラーメッセージを表示します。
						return (void)error(L"クリップボードにアクセスできませんでした");
					}
				}
			};

			switch (p->mode)
			{
			case hive.c_mode.c_scene:
				{
					// シーンをレンダリングします。
					return editor.handle->rendering_scene_video(edit->info->frame, p.release(), copy_to_clipboard);
				}
			case hive.c_mode.c_object:
				{
					// 単一の対象オブジェクトを取得します。
					auto object = get_single_target_object(edit);
					if (!object) return FALSE;

					// オブジェクトをレンダリングします。
					return editor.handle->rendering_object_video(object, edit->info->frame, TRUE, p.release(), copy_to_clipboard);
				}
			}

			return TRUE;
		}
	} action;
}
