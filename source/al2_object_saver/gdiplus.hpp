#pragma once

namespace apn::object_saver
{
	//
	// このクラスはGDI+の処理を担当します。
	//
	inline struct gdiplus_t
	{
		GdiplusStartupInput si;
		GdiplusStartupOutput so;
		ULONG_PTR token;
		ULONG_PTR hook_token;

		//
		// GDI+の初期化処理を実行します。
		//
		BOOL init()
		{
			MY_TRACE_FUNC("");

			// GDI+を初期化します。
			si.SuppressBackgroundThread = TRUE;
			GdiplusStartup(&token, &si, &so);
			so.NotificationHook(&hook_token);

			return TRUE;
		}

		//
		// GDI+の後始末処理を実行します。
		//
		BOOL exit()
		{
			MY_TRACE_FUNC("");

			// GDI+を終了します。
			so.NotificationUnhook(hook_token);
			GdiplusShutdown(token);

			return TRUE;
		}
	} gdiplus;
}
