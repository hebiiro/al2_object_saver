#pragma once

namespace apn::object_saver
{
	//
	// このクラスはこのプログラムのバージョンを管理します。
	//
	inline struct version_t : version_base_t {
		//
		// コンストラクタです。
		//
		version_t() : version_base_t(L"画像出力", L"🐍画像出力🔖", L"r1") {}
	} version;
}
