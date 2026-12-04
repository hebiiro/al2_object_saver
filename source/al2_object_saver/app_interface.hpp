#pragma once

namespace apn::object_saver
{
	//
	// このクラスはアプリケーションのインターフェイスです。
	//
	inline struct app_interface_t {
		//
		// コンストラクタです。
		//
		app_interface_t() { app = this; }

		virtual void save() = 0;
		virtual void copy() = 0;
	} *app = nullptr;
}
