#pragma once

namespace apn::object_saver
{
	//
	// このクラスはコンフィグの入出力を担当します。
	//
	inline struct config_io_t : config_io_base2_t
	{
		//
		// ノードからコンフィグを読み込みます。
		//
		virtual BOOL read_node(n_json& root)
		{
			MY_TRACE_FUNC("");

			read_label(root, "mode", hive.mode, hive.c_mode.labels);
			read_bool(root, "flag_has_alpha", hive.flag_has_alpha);
			read_int(root, "quality", hive.quality);

			return __super::read_node(root);
		}

		//
		// ノードにコンフィグを書き込みます。
		//
		virtual BOOL write_node(n_json& root)
		{
			MY_TRACE_FUNC("");

			write_label(root, "mode", hive.mode, hive.c_mode.labels);
			write_bool(root, "flag_has_alpha", hive.flag_has_alpha);
			write_int(root, "quality", hive.quality);

			return __super::write_node(root);
		}
	} config_io;
}
