#pragma once

namespace apn::object_saver
{
#pragma pack(push)
#pragma pack(1)
	//
	// このクラスはBGRデータです。
	//
	struct pixel_bgr_t { uint8_t b, g, r; };

	//
	// このクラスはBGRAデータです。
	//
	struct pixel_bgra_t { uint8_t b, g, r, a; };
#pragma pack(pop)

	//
	// このクラスはエンコーダです。
	//
	struct encoder_t
	{
		struct __declspec(uuid("557CF406-1A04-11D3-9A73-0000F81EF32E")) k_png;
		struct __declspec(uuid("557CF400-1A04-11D3-9A73-0000F81EF32E")) k_bmp;

		//
		// エンコーダのCLSIDです。
		//
		CLSID clsid = GUID_NULL;

		//
		// エンコーダパラメータです。
		//
		std::unique_ptr<EncoderParameters> encoder_parameters = {};

		//
		// jpegの品質です。
		//
		ULONG quality = {};

		//
		// エンコーダが有効の場合はTRUEを返します。
		//
		operator bool() const
		{
			return clsid != GUID_NULL;
		}

		//
		// エンコーダを初期化します。
		//
		void init(const std::wstring& extension)
		{
			quality = hive.quality;

			if (extension == L".jpg" || extension == L".jpeg")
			{
				get_encoder_clsid(L"image/jpeg", &clsid);

				// jpegの場合は、品質を設定します。
				encoder_parameters = std::make_unique<EncoderParameters>(
					EncoderParameters {
						.Count = 1,
						.Parameter = {{
							.Guid = EncoderQuality,
							.NumberOfValues = 1,
							.Type = EncoderParameterValueTypeLong,
							.Value = &quality
						}}
					});
			}
			else if (extension == L".png") get_encoder_clsid(L"image/png", &clsid);
			else if (extension == L".gif") get_encoder_clsid(L"image/gif", &clsid);
			else if (extension == L".tif" || extension == L".tiff") get_encoder_clsid(L"image/tiff", &clsid);
			else if (extension == L".bmp") get_encoder_clsid(L"image/bmp", &clsid);
		}

		//
		// 画像をエンコードして保存します。
		//
		inline Status save(const std::wstring file_name, Image* image)
		{
			return image->Save(file_name.c_str(), &clsid, encoder_parameters.get());
		}

		//
		// MSDNのコードです。
		//
		inline static int get_encoder_clsid(const WCHAR* format, CLSID* pClsid)
		{
			UINT  num = 0;          // number of image encoders
			UINT  size = 0;         // size of the image encoder array in bytes

			ImageCodecInfo* pImageCodecInfo = NULL;

			GetImageEncodersSize(&num, &size);
			if (size == 0)
				return -1;  // Failure

			pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
			if (pImageCodecInfo == NULL)
				return -1;  // Failure

			GetImageEncoders(num, size, pImageCodecInfo);

			for (UINT j = 0; j < num; ++j)
			{
				if (::lstrcmpW(pImageCodecInfo[j].MimeType, format) == 0)
				{
					*pClsid = pImageCodecInfo[j].Clsid;
					free(pImageCodecInfo);
					return j;  // Success
				}    
			}

			free(pImageCodecInfo);
			return -1;  // Failure
		}
	};

	//
	// このクラスはビットマップを内包します。
	//
	struct bitmap_wrapper_t
	{
		//
		// ビットマップデータです。
		// このデータはBitmapの処理が終わるまで
		// 保持されている必要があります。
		//
		std::vector<BYTE> buffer;

		//
		// ビットマップです。
		// Scan0からビットマップを作成できるのはコンストラクタだけなので
		// スマートポインタにする必要があります。
		//
		std::unique_ptr<Bitmap> bitmap;
	};

	//
	// この関数は映像データからビットマップラッパーを作成して返します。
	//
	inline std::unique_ptr<bitmap_wrapper_t> create_bitmap_wrapper(const void* buffer, int width, int height, int pitch, BOOL flag_has_alpha)
	{
		// ビットマップラッパーを作成します。
		auto bitmap_wrapper = std::make_unique<bitmap_wrapper_t>();

		// 入力バッファを取得します。
		auto input = (const BYTE*)buffer;

		// 出力バッファのピッチ(バイト単位)を算出します。
		auto output_pitch = flag_has_alpha ? (width * 4) : (width * 3 + width % 4);

		// 出力バッファを作成します。
		bitmap_wrapper->buffer.resize(height * output_pitch);

		// アルファありの場合は
		if (flag_has_alpha)
		{
			for (auto y = 0; y < height; y++)
			{
				auto input_line = (const PIXEL_RGBA*)(input + y * pitch);
				auto output_line = (pixel_bgra_t*)(bitmap_wrapper->buffer.data() + y * output_pitch);

				for (auto x = 0; x < width; x++)
				{
					auto& input_pixel = input_line[x];
					auto& output_pixel = output_line[x];

					output_pixel.r = input_pixel.r;
					output_pixel.g = input_pixel.g;
					output_pixel.b = input_pixel.b;
					output_pixel.a = input_pixel.a;
				}
			}
		}
		// アルファなしの場合は
		else
		{
			for (auto y = 0; y < height; y++)
			{
				auto input_line = (const PIXEL_RGBA*)(input + y * pitch);
				auto output_line = (pixel_bgr_t*)(bitmap_wrapper->buffer.data() + y * output_pitch);

				for (auto x = 0; x < width; x++)
				{
					auto& input_pixel = input_line[x];
					auto& output_pixel = output_line[x];

					// アルファが小さいほど黒に近づくように調整します。
					output_pixel.r = input_pixel.r * input_pixel.a / 255;
					output_pixel.g = input_pixel.g * input_pixel.a / 255;
					output_pixel.b = input_pixel.b * input_pixel.a / 255;
				}
			}
		}

		// ビットマップを作成します。
		bitmap_wrapper->bitmap = std::make_unique<Bitmap>(width, height, output_pitch,
			flag_has_alpha ? PixelFormat32bppARGB : PixelFormat24bppRGB, bitmap_wrapper->buffer.data());

		// ビットマップラッパーを返します。
		return bitmap_wrapper;
	}

	//
	// 指定されたエラーメッセージを表示します。
	//
	inline void error(const std::wstring& error_message)
	{
		MY_TRACE_FUNC("");

		// エラーを作成します。
		auto error = std::make_unique<std::wstring>(error_message);

		// メインウィンドウにエラーを送信します。
		::PostMessage(hive.plugin_window, hive.c_message.c_error, 0, (LPARAM)error.release());
	}

	//
	// フォーカスオブジェクトまたは最初の選択オブジェクトを返します。
	//
	inline OBJECT_HANDLE get_single_target_object(EDIT_SECTION* edit)
	{
		// 選択オブジェクトの数を取得します。
		auto nb_selected_objects = edit->get_selected_object_num();

		// 選択オブジェクトが存在する場合は
		if (nb_selected_objects)
		{
			// 最初の選択オブジェクトを返します。
			return edit->get_selected_object(0);
		}
		// 選択オブジェクトが存在しない場合は
		else
		{
			// フォーカスオブジェクトを返します。
			return edit->get_focus_object();
		}
	}
}
