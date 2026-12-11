#include "gow2/boot/boot.h"
#include "shared/mem/heap.h"
#include "sdk/libc/cxxrt.h"
#include "sdk/fs/fios/fios.h"

namespace gowc::assets { void bounds_static_init(); }
namespace gowc::boot { void data_static_init_000ff5e8(); }
namespace gowc::boot { void data_static_init_00116e04(); }
namespace gowc::boot { void data_static_init_00142670(); }
namespace gowc::boot { void data_static_init_0014c3f4(); }
namespace gowc::boot { void data_static_init_001bd8f4(); }
namespace gowc::boot { void data_static_init_001d6d74(); }
namespace gowc::boot { void data_static_init_001fcb04(); }
namespace gowc::boot { void empty_static_init_0018b490(); }
namespace gowc::boot { void empty_static_init_0018f8ec(); }
namespace gowc::boot { void empty_static_init_001a8b40(); }
namespace gowc::boot { void empty_static_init_001d87e4(); }
namespace gowc::boot { void empty_static_init_0021bbbc(); }
namespace gowc::boot { void empty_static_init_00273484(); }
namespace gowc::boot { void empty_static_init_003ed548(); }
namespace gowc::boot { void main_static_init(); }
namespace gowc::engine { void mem_nop(); }
namespace gowc::engine { void rng_static_init(); }
namespace gowc::engine { void stopwatch_static_init(); }
namespace gowc::fx { void spring_nop(); }
namespace gowc::media { void media_state_static_init(); }
namespace gowc::media { void random_vec_static_init(); }
namespace gowc::ps2clock { void static_init(); }
namespace gowc::render { void color_shader_a_static_init(); }
namespace gowc::render { void color_shader_b_static_init(); }
namespace gowc::snd { void job_queue_static_init(); }
namespace gowc::sound { void param_names_static_init(); }
namespace gowc::render { void registry_static_init(); }
namespace gowc::fx { void evaluator_registry_static_init(); }
namespace gowc::core { void platform_name_static_init(); }
namespace gowc::assets { void pool_static_init(); }
namespace gowc::core { void format_string_static_init(); }
namespace gowc::boot { void data_static_init_001dd338(); }
namespace gowc::xpath { void unit140_static_init(); }
namespace gowc::xpath { void unit139_static_init(); }
namespace gowc::xpath { void unit138_static_init(); }
namespace gowc::xpath { void node_set_static_init(); }
namespace gowc::xpath { void lex_static_init(); }
namespace gowc::xpath { void stream_static_init(); }
namespace gowc::xpath { void unit134_static_init(); }
namespace gowc::xpath { void unit133_static_init(); }
namespace gowc::xpath { void processor_static_init(); }
namespace gowc::xml { void tinyxmlparser_static_init(); }
namespace gowc::xml { void tinyxml_static_init(); }
namespace gowc::xml { void xml_small_static_init(); }
namespace gowc::component { void component_static_init(); }
namespace gowc::assets { void identifiers_b_static_init(); }
namespace gowc::assets { void identifiers_a_static_init(); }
namespace gowc::assets { void packages_static_init(); }
namespace gowc::core { void name_slot_static_init(); }
namespace gowc::fx { void evaluators_tail_static_init(); }
namespace gowc::boot { void empty_static_init_00280988(); }
namespace gowc::engine { void zero_vectors_static_init(); }
namespace gowc::render { void entry_static_init(); }
namespace gowc::engine { void scr_cloth_static_init(); }
namespace gowc::game { void weather_static_init2(); }
namespace gowc::game { void lens_flare_static_init2(); }
namespace gowc::game { void far_clip_static_init2(); }
namespace gowc::media { void stream_file_static_init(); }
namespace gowc::boot { void data_static_init_002bab10(); }
namespace gowc::boot { void data_static_init_002b98f4(); }
namespace gowc::boot { void pads_static_init_002b52b8(); }
namespace gowc::boot { void data_static_init_002b2c54(); }
namespace gowc::boot { void data_static_init_002ab1cc(); }
namespace gowc::boot { void data_static_init_002aace8(); }
namespace gowc::boot { void data_static_init_002a688c(); }
namespace gowc::boot { void data_static_init_0028e098(); }
namespace gowc::boot { void data_static_init_0027f648(); }
namespace gowc::boot { void data_static_init_00277674(); }
namespace gowc::boot { void data_static_init_00265d2c(); }
namespace gowc::engine { void camera_def_static_init(); }
namespace gowc::boot { void data_static_init_00252284(); }
namespace gowc::game { void fx_bone_data_static_init(); }
namespace gowc::game { void behaviour_setup_static_init(); }
namespace gowc::render { void render_handles_static_init(); }
namespace gowc::render { void default_shader_static_init(); }
namespace gowc::game { void records_static_init_00142b94(); }
namespace gowc::game { void virtual_wind_static_init(); }
namespace gowc::game { void word_static_init_0013fe24(); }
namespace gowc::game { void shield_static_init(); }
namespace gowc::game { void rope_skinned_static_init(); }
namespace gowc::game { void words_static_init_0012fe6c(); }
namespace gowc::game { void pendulum_static_init(); }
namespace gowc::game { void spline_table_static_init(); }
namespace gowc::game { void modulate_static_init(); }
namespace gowc::game { void byte_table_static_init(); }
namespace gowc::game { void medusa_eye_attack_data_static_init(); }
namespace gowc::game { void records_static_init_00115f08(); }
namespace gowc::game { void object_static_init_001144f4(); }
namespace gowc::game { void list_static_init_001125d8(); }
namespace gowc::game { void records_static_init_0011079c(); }
namespace gowc::game { void grapple_point_static_init(); }
namespace gowc::game { void records_static_init_0010a448(); }
namespace gowc::game { void records_static_init_0010813c(); }
namespace gowc::game { void concussion_instance_data_static_init(); }
namespace gowc::game { void grow_char_instance_data_static_init(); }
namespace gowc::game { void spart_array_static_init(); }
namespace gowc::game { void air_current_static_init(); }
namespace gowc::game { void save_point_static_init(); }
namespace gowc::game { void reactive_static_init(); }
namespace gowc::game { void io_misc_static_init(); }
namespace gowc::game { void player_static_init(); }
namespace gowc::game { void pegasus_enemy_static_init(); }
namespace gowc::game { void pegasus_static_init(); }
namespace gowc::game { void io_tand_f_static_init(); }
namespace gowc::game { void io_csm_static_init(); }
namespace gowc::game { void hero_break_static_init(); }
namespace gowc::game { void enemy1_static_init(); }
namespace gowc::game { void breakable_static_init(); }
namespace gowc::game { void balance_geom_static_init(); }
namespace gowc::game { void arrow_emitter_static_init(); }
namespace gowc::game { void lists_static_init_000f42c4(); }
namespace gowc::game { void validity_disk_static_init(); }
namespace gowc::game { void t_move_static_init(); }
namespace gowc::game { void t_handle_system_static_init(); }
namespace gowc::game { void t_flying_system_static_init(); }
namespace gowc::game { void t_fight_system_static_init(); }
namespace gowc::game { void t_player_effect_system_static_init(); }
namespace gowc::game { void t_chained_static_init(); }
namespace gowc::game { void t_sys_static_init(); }
namespace gowc::game { void t_anim_system_static_init(); }
namespace gowc::game { void objects_static_init_000c9dd0(); }
namespace gowc::game { void odb_effect_static_init(); }
namespace gowc::game { void odb_orb_static_init(); }
namespace gowc::game { void odb_arrow_static_init(); }
namespace gowc::game { void save_files_static_init(); }
namespace gowc::game { void buffer_static_init_000b4680(); }
namespace gowc::game { void handles_static_init_000b3690(); }
namespace gowc::game { void t_iosystem_static_init(); }
namespace gowc::game { void list_static_init_00099008(); }
namespace gowc::game { void block_static_init_0008cc00(); }
namespace gowc::game { void go_passive_ai_static_init(); }
namespace gowc::game { void go_passive_static_init(); }
namespace gowc::game { void go_io_tand_f_static_init(); }
namespace gowc::game { void go_io_csm_static_init(); }
namespace gowc::game { void go_io_static_init(); }
namespace gowc::game { void go_grid_ai_static_init(); }
namespace gowc::game { void vector_static_init_00060a70(); }
namespace gowc::game { void words_static_init_0005afd0(); }
namespace gowc::game { void buffers_static_init_00053c58(); }
namespace gowc::game { void hero_static_init(); }
namespace gowc::game { void fight_static_init(); }
namespace gowc::game { void entities_static_init(); }
namespace gowc::render { void renderer_state_static_init(); }
namespace gowc::render { void color_hashes_static_init(); }
namespace gowc::render { void common_hashes_static_init(); }
namespace gowc::engine { void fieldtest_table_static_init(); }
namespace gowc::game { void ai_functions_static_init2(); }

extern "C" {
}

namespace gowc::boot {

void run_static_initializers() {
    ::gowc::mem::setup_static_init();
    sdk::cxx_runtime_static_init();
    ::gowc::boot::empty_static_init_003ed548();   // @gow2 003884d4
    ::gowc::sound::param_names_static_init();   // @gow2 0048ab44
    ::gowc::xpath::unit140_static_init();   // @gow2 003689c0
    ::gowc::xpath::unit139_static_init();   // @gow2 003683a0
    ::gowc::xpath::unit138_static_init();   // @gow2 00367f18
    ::gowc::xpath::node_set_static_init();   // @gow2 00367e50
    ::gowc::xpath::lex_static_init();   // @gow2 00366550
    ::gowc::xpath::stream_static_init();   // @gow2 0036527c
    ::gowc::xpath::unit134_static_init();   // @gow2 00362728
    ::gowc::xpath::unit133_static_init();   // @gow2 00362398
    ::gowc::xpath::processor_static_init();   // @gow2 0036034c
    ::gowc::xml::tinyxmlparser_static_init();   // @gow2 003583f0
    ::gowc::xml::tinyxml_static_init();   // @gow2 00351fa4
    ::gowc::xml::xml_small_static_init();   // @gow2 00345f88
    ::gowc::component::component_static_init();   // @gow2 00343ca0
    ::gowc::assets::identifiers_b_static_init();   // @gow2 0033c1dc
    ::gowc::assets::identifiers_a_static_init();   // @gow2 00338abc
    ::gowc::assets::packages_static_init();   // @gow2 003294b8
    ::gowc::boot::empty_static_init_00273484();   // @gow2 0032779c
    ::gowc::engine::zero_vectors_static_init();   // @gow2 003276b8
    ::gowc::render::entry_static_init();   // @gow2 003209c4
    ::gowc::render::color_shader_b_static_init();   // @gow2 00320388
    fios::static_init();
    ::gowc::boot::empty_static_init_003ed548();   // @gow2 00457818
    ::gowc::snd::job_queue_static_init();   // @gow2 004550b4
    ::gowc::engine::scr_cloth_static_init();   // @gow2 002e1e68
    ::gowc::boot::data_static_init_001dd338();   // @gow2 002d60ac
    ::gowc::boot::empty_static_init_001d87e4();   // @gow2 002d16b8
    ::gowc::boot::data_static_init_001d6d74();   // @gow2 002cff30
    ::gowc::media::stream_file_static_init();   // @gow2 002bf59c
    ::gowc::boot::data_static_init_002bab10();   // @gow2 002bab10
    ::gowc::boot::data_static_init_002b98f4();   // @gow2 002b98f4
    ::gowc::media::random_vec_static_init();   // @gow2 002b7cb0
    // @gow2 002b7170
    ::gowc::boot::pads_static_init_002b52b8();   // @gow2 002b52b8
    ::gowc::media::media_state_static_init();   // @gow2 002b44dc
    ::gowc::boot::data_static_init_002b2c54();   // @gow2 002b2c54
    ::gowc::boot::data_static_init_001bd8f4();   // @gow2 002b2408
    ::gowc::boot::empty_static_init_001a8b40();   // @gow2 002b07cc
    ::gowc::boot::data_static_init_002ab1cc();   // @gow2 002ab1cc
    ::gowc::boot::data_static_init_002aace8();   // @gow2 002aace8
    ::gowc::boot::data_static_init_002a688c();   // @gow2 002a688c
    ::gowc::boot::empty_static_init_001a8b40();   // @gow2 0029ee74
    ::gowc::boot::data_static_init_0028e098();   // @gow2 0028e098
    // @gow2 0028c174
    ::gowc::boot::empty_static_init_0018f8ec();   // @gow2 00285c34
    ::gowc::boot::empty_static_init_00280988();
    ::gowc::boot::data_static_init_0027f648();   // @gow2 0027f648
    ::gowc::boot::data_static_init_00277674();   // @gow2 00277674
    ::gowc::boot::data_static_init_00265d2c();   // @gow2 00265d2c
    ::gowc::engine::camera_def_static_init();   // @gow2 0026445c
    ::gowc::engine::rng_static_init();   // @gow2 00264218
    ::gowc::engine::mem_nop();   // @gow2 002628c8
    ::gowc::mem::setup_static_init_late();
    ::gowc::ps2clock::static_init();   // @gow2 0025be14
    ::gowc::boot::data_static_init_00252284();   // @gow2 00252284
    ::gowc::render::renderer_state_static_init();   // @gow2 0024a3c8
    ::gowc::boot::data_static_init_0014c3f4();   // @gow2 0023ebb4
    ::gowc::game::fx_bone_data_static_init();   // @gow2 0023826c
    ::gowc::engine::fieldtest_table_static_init();   // @gow2 002354cc
    ::gowc::boot::data_static_init_00142670();   // @gow2 0023519c
    ::gowc::boot::main_static_init();   // @gow2 00233a6c
    // @gow2 00230538
    ::gowc::game::behaviour_setup_static_init();   // @gow2 0022e0ec
    ::gowc::boot::data_static_init_00116e04();   // @gow2 0020e248
    ::gowc::assets::bounds_static_init();   // @gow2 001f5c48
    ::gowc::core::format_string_static_init();   // @gow2 001f2a58
    ::gowc::assets::pool_static_init();   // @gow2 001ef2c0
    ::gowc::core::name_slot_static_init();   // @gow2 001e83c4
    ::gowc::fx::evaluators_tail_static_init();   // @gow2 001e40b0
    ::gowc::core::platform_name_static_init();   // @gow2 001dee78
    ::gowc::fx::evaluator_registry_static_init();   // @gow2 001a72b0
    ::gowc::engine::stopwatch_static_init();   // @gow2 001942e0
    ::gowc::boot::data_static_init_000ff5e8();   // @gow2 0018fb50
    ::gowc::render::render_handles_static_init();   // @gow2 00182a98
    ::gowc::render::default_shader_static_init();   // @gow2 00180448
    ::gowc::render::registry_static_init();   // @gow2 00170e1c
    ::gowc::boot::empty_static_init_0021bbbc();   // @gow2 0016d8bc
    ::gowc::render::color_hashes_static_init();   // @gow2 00167f50
    ::gowc::render::common_hashes_static_init();   // @gow2 001651f0
    ::gowc::boot::data_static_init_001fcb04();   // @gow2 0015613c
    ::gowc::game::records_static_init_00142b94();   // @gow2 00142b94
    ::gowc::game::weather_static_init2();   // @gow2 001411c4
    ::gowc::game::virtual_wind_static_init();   // @gow2 00141154
    ::gowc::game::word_static_init_0013fe24();   // @gow2 0013fe24
    ::gowc::game::shield_static_init();   // @gow2 00136ce4
    ::gowc::game::rope_skinned_static_init();   // @gow2 001314f0
    ::gowc::game::words_static_init_0012fe6c();   // @gow2 0012fe6c
    ::gowc::game::pendulum_static_init();   // @gow2 0012ca2c
    ::gowc::game::spline_table_static_init();   // @gow2 001220d8
    ::gowc::game::modulate_static_init();   // @gow2 0011e36c
    ::gowc::game::byte_table_static_init();   // @gow2 0011cdf8
    ::gowc::game::medusa_eye_attack_data_static_init();   // @gow2 0011905c
    ::gowc::game::records_static_init_00115f08();   // @gow2 00115f08
    ::gowc::game::lens_flare_static_init2();   // @gow2 00115494
    ::gowc::game::object_static_init_001144f4();   // @gow2 001144f4
    ::gowc::game::list_static_init_001125d8();   // @gow2 001125d8
    ::gowc::game::records_static_init_0011079c();   // @gow2 0011079c
    ::gowc::game::grapple_point_static_init();   // @gow2 0010fa98
    ::gowc::game::far_clip_static_init2();   // @gow2 0010bf6c
    ::gowc::game::records_static_init_0010a448();   // @gow2 0010a448
    ::gowc::game::records_static_init_0010813c();   // @gow2 0010813c
    ::gowc::game::concussion_instance_data_static_init();   // @gow2 001048e0
    ::gowc::game::grow_char_instance_data_static_init();   // @gow2 001019f4
    ::gowc::game::spart_array_static_init();   // @gow2 000fe270
    ::gowc::boot::main_static_init();   // @gow2 000fbea4
    ::gowc::game::air_current_static_init();   // @gow2 000fb864
    ::gowc::game::save_point_static_init();   // @gow2 000fb798
    ::gowc::game::reactive_static_init();   // @gow2 000fb354
    ::gowc::game::io_misc_static_init();   // @gow2 000fae04
    ::gowc::game::player_static_init();   // @gow2 000fa938
    ::gowc::game::pegasus_enemy_static_init();   // @gow2 000fa2b8
    ::gowc::game::pegasus_static_init();   // @gow2 000f9ce8
    ::gowc::game::io_tand_f_static_init();   // @gow2 000f99a4
    ::gowc::game::io_csm_static_init();   // @gow2 000f94d8
    ::gowc::game::hero_break_static_init();   // @gow2 000f900c
    ::gowc::game::enemy1_static_init();   // @gow2 000f8764
    ::gowc::game::breakable_static_init();   // @gow2 000f8238
    ::gowc::game::balance_geom_static_init();   // @gow2 000f7ea4
    ::gowc::game::arrow_emitter_static_init();   // @gow2 000f79c8
    ::gowc::game::lists_static_init_000f42c4();   // @gow2 000f42c4
    ::gowc::game::validity_disk_static_init();   // @gow2 000f18a4
    ::gowc::game::t_move_static_init();   // @gow2 000e5234
    ::gowc::game::t_handle_system_static_init();   // @gow2 000e2ad0
    ::gowc::game::t_flying_system_static_init();   // @gow2 000e1e88
    ::gowc::game::t_fight_system_static_init();   // @gow2 000e1ca8
    ::gowc::game::t_player_effect_system_static_init();   // @gow2 000dee80
    ::gowc::game::t_chained_static_init();   // @gow2 000d5314
    ::gowc::game::t_sys_static_init();   // @gow2 000d1978
    ::gowc::game::t_anim_system_static_init();   // @gow2 000cf4ec
    ::gowc::game::objects_static_init_000c9dd0();   // @gow2 000c9dd0
    ::gowc::game::odb_effect_static_init();   // @gow2 000c6fe4
    ::gowc::game::odb_orb_static_init();   // @gow2 000c4138
    ::gowc::game::odb_arrow_static_init();   // @gow2 000bd09c
    ::gowc::game::save_files_static_init();   // @gow2 000bb9b0
    ::gowc::game::buffer_static_init_000b4680();   // @gow2 000b4680
    ::gowc::game::handles_static_init_000b3690();   // @gow2 000b3690
    ::gowc::fx::spring_nop();   // @gow2 000ac4c4
    // @gow2 000a994c
    ::gowc::game::t_iosystem_static_init();   // @gow2 0009c98c
    ::gowc::game::list_static_init_00099008();   // @gow2 00099008
    ::gowc::game::block_static_init_0008cc00();   // @gow2 0008cc00
    ::gowc::game::go_passive_ai_static_init();   // @gow2 00081500
    ::gowc::game::go_passive_static_init();   // @gow2 0007c134
    ::gowc::game::go_io_tand_f_static_init();   // @gow2 00079734
    ::gowc::game::go_io_csm_static_init();   // @gow2 00078db8
    ::gowc::game::go_io_static_init();   // @gow2 00073dc0
    ::gowc::game::go_grid_ai_static_init();   // @gow2 00071b58
    ::gowc::game::vector_static_init_00060a70();   // @gow2 00060a70
    ::gowc::game::words_static_init_0005afd0();   // @gow2 0005afd0
    ::gowc::game::buffers_static_init_00053c58();   // @gow2 00053c58
    ::gowc::game::hero_static_init();   // @gow2 00046d44
    ::gowc::game::fight_static_init();   // @gow2 0002f3a8
    ::gowc::game::entities_static_init();   // @gow2 0001ae58
    ::gowc::game::ai_functions_static_init2();   // @gow2 00013474
    ::gowc::boot::main_static_init();   // @gow2 000108ac
}

}
