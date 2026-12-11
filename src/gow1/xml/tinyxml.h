#pragma once
#include "gow1/xml/std_string.h"
#include "gowc/types.h"

namespace gowc::xml {

struct TiXmlBase;
struct TiXmlNode;
struct TiXmlDocument;
struct TiXmlElement;
struct TiXmlComment;
struct TiXmlUnknown;
struct TiXmlText;
struct TiXmlDeclaration;
struct TiXmlAttribute;
struct TiXmlParsingData;

enum TiXmlEncoding : s32 {
    TIXML_ENCODING_UNKNOWN = 0,
    TIXML_ENCODING_UTF8 = 1,
    TIXML_ENCODING_LEGACY = 2,
};
constexpr TiXmlEncoding TIXML_DEFAULT_ENCODING = TIXML_ENCODING_UNKNOWN;

enum NodeType : s32 {
    NODE_DOCUMENT = 0,
    NODE_ELEMENT = 1,
    NODE_COMMENT = 2,
    NODE_UNKNOWN = 3,
    NODE_TEXT = 4,
    NODE_DECLARATION = 5,
};

enum : s32 {
    TIXML_NO_ERROR = 0,
    TIXML_ERROR,
    TIXML_ERROR_OPENING_FILE,
    TIXML_ERROR_OUT_OF_MEMORY,
    TIXML_ERROR_PARSING_ELEMENT,
    TIXML_ERROR_FAILED_TO_READ_ELEMENT_NAME,
    TIXML_ERROR_READING_ELEMENT_VALUE,
    TIXML_ERROR_READING_ATTRIBUTES,
    TIXML_ERROR_PARSING_EMPTY,
    TIXML_ERROR_READING_END_TAG,
    TIXML_ERROR_PARSING_UNKNOWN,
    TIXML_ERROR_PARSING_COMMENT,
    TIXML_ERROR_PARSING_DECLARATION,
    TIXML_ERROR_DOCUMENT_EMPTY,
    TIXML_ERROR_EMBEDDED_NULL,
    TIXML_ERROR_PARSING_CDATA,
    TIXML_ERROR_STRING_COUNT
};

enum : s32 {
    TIXML_SUCCESS = 0,
    TIXML_NO_ATTRIBUTE = 1,
    TIXML_WRONG_TYPE = 2,
};

struct TiXmlBaseVt {
    void (*dtor)(TiXmlBase* self);                                       // 0x00
    void (*destroy)(TiXmlBase* self);                                    // 0x04
    void (*print)(const TiXmlBase* self, File* cfile, s32 depth);        // 0x08
    const char* (*parse)(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                         TiXmlEncoding encoding);                        // 0x0c
    void (*stream_out)(const TiXmlBase* self, StdOStream* out);          // 0x10
};

struct TiXmlNodeVt : TiXmlBaseVt {
    const TiXmlDocument* (*to_document_c)(const TiXmlNode* self);        // 0x14
    const TiXmlElement* (*to_element_c)(const TiXmlNode* self);          // 0x18
    const TiXmlComment* (*to_comment_c)(const TiXmlNode* self);          // 0x1c
    const TiXmlUnknown* (*to_unknown_c)(const TiXmlNode* self);          // 0x20
    const TiXmlText* (*to_text_c)(const TiXmlNode* self);                // 0x24
    const TiXmlDeclaration* (*to_declaration_c)(const TiXmlNode* self);  // 0x28
    TiXmlDocument* (*to_document)(TiXmlNode* self);                      // 0x2c
    TiXmlElement* (*to_element)(TiXmlNode* self);                        // 0x30
    TiXmlComment* (*to_comment)(TiXmlNode* self);                        // 0x34
    TiXmlUnknown* (*to_unknown)(TiXmlNode* self);                        // 0x38
    TiXmlText* (*to_text)(TiXmlNode* self);                              // 0x3c
    TiXmlDeclaration* (*to_declaration)(TiXmlNode* self);                // 0x40
    TiXmlNode* (*clone)(const TiXmlNode* self);                          // 0x44
    void (*stream_in)(TiXmlNode* self, StdIStream* in, StdString* tag);  // 0x48
};

extern const TiXmlBaseVt g_base_vt;
extern const TiXmlBaseVt g_attribute_vt;
extern const TiXmlNodeVt g_node_vt;
extern const TiXmlNodeVt g_unknown_vt;
extern const TiXmlNodeVt g_declaration_vt;
extern const TiXmlNodeVt g_text_vt;
extern const TiXmlNodeVt g_comment_vt;
extern const TiXmlNodeVt g_element_vt;
extern const TiXmlNodeVt g_document_vt;

struct TiXmlCursor {
    be<s32> row;   // 0x00
    be<s32> col;   // 0x04
};
GOWC_SIZE(TiXmlCursor, 8);

struct TiXmlBase {
    bep<const TiXmlBaseVt> vt;   // 0x00
    TiXmlCursor location;        // 0x04
    bep<void> userData;          // 0x0c
};
GOWC_SIZE(TiXmlBase, 0x10);

struct TiXmlNode : TiXmlBase {
    bep<TiXmlNode> parent;       // 0x10
    be<s32> type;                // 0x14
    bep<TiXmlNode> firstChild;   // 0x18
    bep<TiXmlNode> lastChild;    // 0x1c
    StdString value;             // 0x20
    bep<TiXmlNode> prev;         // 0x3c
    bep<TiXmlNode> next;         // 0x40
};
GOWC_SIZE(TiXmlNode, 0x44);

struct TiXmlAttribute : TiXmlBase {
    bep<TiXmlDocument> document;   // 0x10
    StdString name;                // 0x14
    StdString value;               // 0x30
    bep<TiXmlAttribute> prev;      // 0x4c
    bep<TiXmlAttribute> next;      // 0x50
};
GOWC_SIZE(TiXmlAttribute, 0x54);

struct TiXmlAttributeSet {
    TiXmlAttribute sentinel;   // 0x00
};
GOWC_SIZE(TiXmlAttributeSet, 0x54);

struct TiXmlElement : TiXmlNode {
    TiXmlAttributeSet attributeSet;   // 0x44
};
GOWC_SIZE(TiXmlElement, 0x98);

struct TiXmlComment : TiXmlNode {};
GOWC_SIZE(TiXmlComment, 0x44);

struct TiXmlUnknown : TiXmlNode {};
GOWC_SIZE(TiXmlUnknown, 0x44);

struct TiXmlText : TiXmlNode {
    bool cdata;    // 0x44
    u8 _pad[3];
};
GOWC_SIZE(TiXmlText, 0x48);

struct TiXmlDeclaration : TiXmlNode {
    StdString version;      // 0x44
    StdString encoding;     // 0x60
    StdString standalone;   // 0x7c
};
GOWC_SIZE(TiXmlDeclaration, 0x98);

struct TiXmlDocument : TiXmlNode {
    bool error;                  // 0x44
    u8 _pad45[3];
    be<s32> errorId;             // 0x48
    StdString errorDesc;         // 0x4c
    be<s32> tabsize;             // 0x68
    TiXmlCursor errorLocation;   // 0x6c
    bool useMicrosoftBOM;        // 0x74
    u8 _pad75[3];
};
GOWC_SIZE(TiXmlDocument, 0x78);

struct TiXmlHandle {
    bep<TiXmlNode> node;
};
GOWC_SIZE(TiXmlHandle, 4);

struct TiXmlParsingData {
    TiXmlCursor cursor;      // 0x00
    bep<const char> stamp;   // 0x08
    be<s32> tabsize;         // 0x0c
};
GOWC_SIZE(TiXmlParsingData, 0x10);

struct StringToBuffer {
    bep<char> buffer;
};

struct ActionItem {
    be<s32> action;     // 0x00
    be<s32> nb_arg_1;   // 0x04
    be<s32> nb_arg_2;   // 0x08
    StdString literal;  // 0x0c
};
GOWC_SIZE(ActionItem, 0x28);

struct ActionStore {
    be<s32> size;                    // 0x00
    be<s32> position;                // 0x04
    be<s32> alloc;                   // 0x08
    bep<bep<ActionItem>> list;       // 0x0c
};
GOWC_SIZE(ActionStore, 0x10);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(TiXmlNode, parent, 0x10);
GOWC_OFFSET(TiXmlNode, value, 0x20);
GOWC_OFFSET(TiXmlNode, prev, 0x3c);
GOWC_OFFSET(TiXmlNode, next, 0x40);
GOWC_OFFSET(TiXmlAttribute, document, 0x10);
GOWC_OFFSET(TiXmlAttribute, name, 0x14);
GOWC_OFFSET(TiXmlAttribute, value, 0x30);
GOWC_OFFSET(TiXmlAttribute, next, 0x50);
GOWC_OFFSET(TiXmlElement, attributeSet, 0x44);
GOWC_OFFSET(TiXmlText, cdata, 0x44);
GOWC_OFFSET(TiXmlDeclaration, version, 0x44);
GOWC_OFFSET(TiXmlDeclaration, encoding, 0x60);
GOWC_OFFSET(TiXmlDeclaration, standalone, 0x7c);
GOWC_OFFSET(TiXmlDocument, error, 0x44);
GOWC_OFFSET(TiXmlDocument, errorId, 0x48);
GOWC_OFFSET(TiXmlDocument, errorDesc, 0x4c);
GOWC_OFFSET(TiXmlDocument, tabsize, 0x68);
GOWC_OFFSET(TiXmlDocument, errorLocation, 0x6c);
GOWC_OFFSET(TiXmlDocument, useMicrosoftBOM, 0x74);
GOWC_OFFSET(ActionItem, literal, 0x0c);
#pragma clang diagnostic pop

struct Entity {
    const char* str;
    u32 strLength;
    char chr;
};
constexpr int NUM_ENTITY = 5;
extern const Entity g_entity[NUM_ENTITY];
extern const char* const g_error_string[TIXML_ERROR_STRING_COUNT];
extern bool g_condense_white_space;
extern const s32 g_utf8_byte_table[256];
extern const u32 g_first_byte_mark[7];

void action_store_destruct(ActionStore* self);
void action_store_add(ActionStore* self, s32 action, s32 nb_arg_1, s32 nb_arg_2,
                      const char* literal);
void action_store_get(ActionStore* self, s32 entry, s32* action, s32* nb_arg_1, s32* nb_arg_2,
                      StdString* literal);

void string_to_buffer_construct(StringToBuffer* self, const StdString* str);
void string_to_buffer_destruct(StringToBuffer* self);
void base_put_string(const StdString* str, StdString* out);
void base_put_string(const StdString* str, StdOStream* stream);
void base_convert_utf32_to_utf8(u32 input, char* output, s32* length);
int base_is_alpha(u8 any_byte, TiXmlEncoding encoding);
int base_is_alnum(u8 any_byte, TiXmlEncoding encoding);
const char* base_skip_white_space(const char* p, TiXmlEncoding encoding);
bool base_string_equal(const char* p, const char* tag, bool ignore_case,
                       TiXmlEncoding encoding);
const char* base_read_name(const char* p, StdString* name, TiXmlEncoding encoding);
const char* base_get_entity(const char* p, char* value, s32* length, TiXmlEncoding encoding);
const char* base_read_text(const char* in, StdString* text, bool trim_white_space, const char* end_tag,
                           bool ignore_case, TiXmlEncoding encoding);
bool base_stream_white_space(StdIStream* in, StdString* tag);
bool base_stream_to(StdIStream* in, int character, StdString* tag);

void parsing_data_stamp(TiXmlParsingData* self, const char* now, TiXmlEncoding encoding);

const TiXmlDocument* node_to_document_c(const TiXmlNode* self);
const TiXmlElement* node_to_element_c(const TiXmlNode* self);
const TiXmlComment* node_to_comment_c(const TiXmlNode* self);
const TiXmlUnknown* node_to_unknown_c(const TiXmlNode* self);
const TiXmlText* node_to_text_c(const TiXmlNode* self);
const TiXmlDeclaration* node_to_declaration_c(const TiXmlNode* self);
TiXmlDocument* node_to_document(TiXmlNode* self);
TiXmlElement* node_to_element(TiXmlNode* self);
TiXmlComment* node_to_comment(TiXmlNode* self);
TiXmlUnknown* node_to_unknown(TiXmlNode* self);
TiXmlText* node_to_text(TiXmlNode* self);
TiXmlDeclaration* node_to_declaration(TiXmlNode* self);
const TiXmlElement* element_to_element_c(const TiXmlNode* self);
TiXmlElement* element_to_element(TiXmlNode* self);
const TiXmlComment* comment_to_comment_c(const TiXmlNode* self);
TiXmlComment* comment_to_comment(TiXmlNode* self);
const TiXmlText* text_to_text_c(const TiXmlNode* self);
TiXmlText* text_to_text(TiXmlNode* self);
const TiXmlDeclaration* declaration_to_declaration_c(const TiXmlNode* self);
TiXmlDeclaration* declaration_to_declaration(TiXmlNode* self);
const TiXmlUnknown* unknown_to_unknown_c(const TiXmlNode* self);
TiXmlUnknown* unknown_to_unknown(TiXmlNode* self);
void base_destruct(TiXmlBase* self);
void base_destroy(TiXmlBase* self);
void unknown_destruct(TiXmlBase* self);
void unknown_destroy(TiXmlBase* self);
void text_destruct(TiXmlBase* self);
void text_destroy(TiXmlBase* self);
void comment_destruct(TiXmlBase* self);
void comment_destroy(TiXmlBase* self);
void declaration_destruct(TiXmlBase* self);
void declaration_destroy(TiXmlBase* self);

void node_construct(TiXmlNode* self, NodeType type);
void node_destruct(TiXmlBase* self);
void node_destroy(TiXmlBase* self);
void node_copy_to(const TiXmlNode* self, TiXmlNode* target);
void node_clear(TiXmlNode* self);
TiXmlNode* node_link_end_child(TiXmlNode* self, TiXmlNode* add_this);
TiXmlNode* node_insert_end_child(TiXmlNode* self, const TiXmlNode* add_this);
TiXmlNode* node_insert_before_child(TiXmlNode* self, TiXmlNode* before_this,
                                    const TiXmlNode* add_this);
TiXmlNode* node_insert_after_child(TiXmlNode* self, TiXmlNode* after_this,
                                   const TiXmlNode* add_this);
TiXmlNode* node_replace_child(TiXmlNode* self, TiXmlNode* replace_this,
                              const TiXmlNode* with_this);
bool node_remove_child(TiXmlNode* self, TiXmlNode* remove_this);
const TiXmlNode* node_first_child(const TiXmlNode* self, const char* value);
TiXmlNode* node_first_child(TiXmlNode* self, const char* value);
const TiXmlNode* node_last_child(const TiXmlNode* self, const char* value);
TiXmlNode* node_last_child(TiXmlNode* self, const char* value);
const TiXmlNode* node_iterate_children(const TiXmlNode* self, const TiXmlNode* previous);
TiXmlNode* node_iterate_children(TiXmlNode* self, TiXmlNode* previous);
const TiXmlNode* node_iterate_children(const TiXmlNode* self, const char* value,
                                       const TiXmlNode* previous);
TiXmlNode* node_iterate_children(TiXmlNode* self, const char* value, TiXmlNode* previous);
const TiXmlNode* node_previous_sibling(const TiXmlNode* self, const char* value);
TiXmlNode* node_previous_sibling(TiXmlNode* self, const char* value);
const TiXmlNode* node_next_sibling(const TiXmlNode* self, const char* value);
TiXmlNode* node_next_sibling(TiXmlNode* self, const char* value);
const TiXmlElement* node_next_sibling_element(const TiXmlNode* self);
TiXmlElement* node_next_sibling_element(TiXmlNode* self);
const TiXmlElement* node_next_sibling_element(const TiXmlNode* self, const char* value);
TiXmlElement* node_next_sibling_element(TiXmlNode* self, const char* value);
const TiXmlElement* node_first_child_element(const TiXmlNode* self);
TiXmlElement* node_first_child_element(TiXmlNode* self);
const TiXmlElement* node_first_child_element(const TiXmlNode* self, const char* value);
TiXmlElement* node_first_child_element(TiXmlNode* self, const char* value);
const TiXmlDocument* node_get_document(const TiXmlNode* self);
TiXmlDocument* node_get_document(TiXmlNode* self);
TiXmlNode* node_identify(TiXmlNode* self, const char* start, TiXmlEncoding encoding);
StdOStream* ostream_put_node(StdOStream* out, const TiXmlNode* base);
StdIStream* istream_get_node(StdIStream* in, TiXmlNode* base);
StdString* string_put_node(StdString* out, const TiXmlNode* base);

TiXmlHandle* handle_first_child(TiXmlHandle* ret, const TiXmlHandle* self);
TiXmlHandle* handle_first_child(TiXmlHandle* ret, const TiXmlHandle* self, const char* value);
TiXmlHandle* handle_first_child_element(TiXmlHandle* ret, const TiXmlHandle* self);
TiXmlHandle* handle_first_child_element(TiXmlHandle* ret, const TiXmlHandle* self,
                                        const char* value);
TiXmlHandle* handle_child(TiXmlHandle* ret, const TiXmlHandle* self, s32 index);
TiXmlHandle* handle_child(TiXmlHandle* ret, const TiXmlHandle* self, const char* value, s32 index);
TiXmlHandle* handle_child_element(TiXmlHandle* ret, const TiXmlHandle* self, s32 index);
TiXmlHandle* handle_child_element(TiXmlHandle* ret, const TiXmlHandle* self, const char* value,
                                  s32 index);

void attribute_destruct(TiXmlAttribute* self);
const TiXmlAttribute* attribute_next(const TiXmlAttribute* self);
TiXmlAttribute* attribute_next(TiXmlAttribute* self);
const TiXmlAttribute* attribute_previous(const TiXmlAttribute* self);
TiXmlAttribute* attribute_previous(TiXmlAttribute* self);
int attribute_query_int_value(const TiXmlAttribute* self, s32* ival);
int attribute_query_double_value(const TiXmlAttribute* self, double* dval);
int attribute_int_value(const TiXmlAttribute* self);
double attribute_double_value(const TiXmlAttribute* self);
void attribute_set_int_value(TiXmlAttribute* self, int value);
void attribute_set_double_value(TiXmlAttribute* self, double value);
void attribute_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* attribute_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                            TiXmlEncoding encoding);
void attribute_stream_out(const TiXmlBase* self, StdOStream* out);

void attribute_set_construct(TiXmlAttributeSet* self);
void attribute_set_add(TiXmlAttributeSet* self, TiXmlAttribute* add_me);
void attribute_set_remove(TiXmlAttributeSet* self, TiXmlAttribute* remove_me);
const TiXmlAttribute* attribute_set_find(const TiXmlAttributeSet* self, const StdString* name);
TiXmlAttribute* attribute_set_find(TiXmlAttributeSet* self, const StdString* name);

void element_construct(TiXmlElement* self, const char* value);
void element_construct(TiXmlElement* self, const StdString* value);
void element_construct_copy(TiXmlElement* self, const TiXmlElement* copy);
void element_destruct(TiXmlBase* self);
void element_destroy(TiXmlBase* self);
void element_assign(TiXmlElement* self, const TiXmlElement* base);
void element_clear_this(TiXmlElement* self);
void element_copy_to(const TiXmlElement* self, TiXmlElement* target);
const char* element_attribute(const TiXmlElement* self, const char* name);
const char* element_attribute(const TiXmlElement* self, const char* name, s32* i);
const char* element_attribute(const TiXmlElement* self, const char* name, double* d);
int element_query_int_attribute(const TiXmlElement* self, const char* name, s32* ival);
int element_query_double_attribute(const TiXmlElement* self, const char* name, double* dval);
void element_set_attribute(TiXmlElement* self, const char* name, const char* value);
void element_set_attribute(TiXmlElement* self, const char* name, int value);
void element_set_attribute(TiXmlElement* self, const StdString* name, const StdString* value);
void element_set_attribute(TiXmlElement* self, const StdString* name, int value);
void element_set_double_attribute(TiXmlElement* self, const char* name, double value);
void element_remove_attribute(TiXmlElement* self, const char* name);
const char* element_get_text(const TiXmlElement* self);
const char* element_read_value(TiXmlElement* self, const char* in, TiXmlParsingData* data,
                               TiXmlEncoding encoding);
void element_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* element_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                          TiXmlEncoding encoding);
void element_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* element_clone(const TiXmlNode* self);
void element_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void comment_construct_copy(TiXmlComment* self, const TiXmlComment* copy);
void comment_assign(TiXmlComment* self, const TiXmlComment* base);
void comment_copy_to(const TiXmlComment* self, TiXmlComment* target);
void comment_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* comment_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                          TiXmlEncoding encoding);
void comment_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* comment_clone(const TiXmlNode* self);
void comment_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void unknown_copy_to(const TiXmlUnknown* self, TiXmlUnknown* target);
void unknown_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* unknown_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                          TiXmlEncoding encoding);
void unknown_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* unknown_clone(const TiXmlNode* self);
void unknown_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void text_copy_to(const TiXmlText* self, TiXmlText* target);
bool text_blank(const TiXmlText* self);
void text_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* text_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                       TiXmlEncoding encoding);
void text_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* text_clone(const TiXmlNode* self);
void text_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void declaration_construct(TiXmlDeclaration* self, const char* version, const char* encoding,
                           const char* standalone);
void declaration_construct(TiXmlDeclaration* self, const StdString* version, const StdString* encoding,
                           const StdString* standalone);
void declaration_construct_copy(TiXmlDeclaration* self, const TiXmlDeclaration* copy);
void declaration_assign(TiXmlDeclaration* self, const TiXmlDeclaration* copy);
void declaration_copy_to(const TiXmlDeclaration* self, TiXmlDeclaration* target);
void declaration_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* declaration_parse(TiXmlBase* self, const char* p, TiXmlParsingData* data,
                              TiXmlEncoding encoding);
void declaration_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* declaration_clone(const TiXmlNode* self);
void declaration_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void document_construct(TiXmlDocument* self);
void document_construct(TiXmlDocument* self, const char* document_name);
void document_construct(TiXmlDocument* self, const StdString* document_name);
void document_construct_copy(TiXmlDocument* self, const TiXmlDocument* copy);
void document_assign(TiXmlDocument* self, const TiXmlDocument* copy);
void document_copy_to(const TiXmlDocument* self, TiXmlDocument* target);
bool document_load_file(TiXmlDocument* self, TiXmlEncoding encoding);
bool document_load_file(TiXmlDocument* self, const char* filename, TiXmlEncoding encoding);
bool document_load_file(TiXmlDocument* self, File* file, TiXmlEncoding encoding);
bool document_save_file(const TiXmlDocument* self);
bool document_save_file(const TiXmlDocument* self, const char* filename);
bool document_save_file(const TiXmlDocument* self, File* fp);
void document_set_error(TiXmlDocument* self, s32 err, const char* error_location, TiXmlParsingData* data,
                        TiXmlEncoding encoding);
void document_print(const TiXmlBase* self, File* cfile, s32 depth);
const char* document_parse(TiXmlBase* self, const char* p, TiXmlParsingData* prev_data,
                           TiXmlEncoding encoding);
void document_stream_out(const TiXmlBase* self, StdOStream* out);
TiXmlNode* document_clone(const TiXmlNode* self);
void document_stream_in(TiXmlNode* self, StdIStream* in, StdString* tag);

void static_init_and_destruction_small(int initialize, int priority);
void xml_small_static_init();
void xml_small_static_term();
void static_init_and_destruction_tinyxml(int initialize, int priority);
void tinyxml_static_init();
void tinyxml_static_term();
void static_init_and_destruction_parser(int initialize, int priority);
void tinyxmlparser_static_init();
void tinyxmlparser_static_term();

inline const TiXmlNodeVt* node_vt(const TiXmlNode* n) { return static_cast<const TiXmlNodeVt*>(n->vt.get()); }
inline void destroy(TiXmlBase* b) { b->vt->destroy(b); }
inline void print(const TiXmlBase* b, File* cfile, s32 depth) { b->vt->print(b, cfile, depth); }
inline const char* parse(TiXmlBase* b, const char* p, TiXmlParsingData* data, TiXmlEncoding encoding) {
    return b->vt->parse(b, p, data, encoding);
}
inline void stream_out(const TiXmlBase* b, StdOStream* out) { b->vt->stream_out(b, out); }
inline const TiXmlDocument* to_document(const TiXmlNode* n) { return node_vt(n)->to_document_c(n); }
inline const TiXmlElement* to_element(const TiXmlNode* n) { return node_vt(n)->to_element_c(n); }
inline const TiXmlComment* to_comment(const TiXmlNode* n) { return node_vt(n)->to_comment_c(n); }
inline const TiXmlUnknown* to_unknown(const TiXmlNode* n) { return node_vt(n)->to_unknown_c(n); }
inline const TiXmlText* to_text(const TiXmlNode* n) { return node_vt(n)->to_text_c(n); }
inline const TiXmlDeclaration* to_declaration(const TiXmlNode* n) { return node_vt(n)->to_declaration_c(n); }
inline TiXmlDocument* to_document(TiXmlNode* n) { return node_vt(n)->to_document(n); }
inline TiXmlElement* to_element(TiXmlNode* n) { return node_vt(n)->to_element(n); }
inline TiXmlComment* to_comment(TiXmlNode* n) { return node_vt(n)->to_comment(n); }
inline TiXmlUnknown* to_unknown(TiXmlNode* n) { return node_vt(n)->to_unknown(n); }
inline TiXmlText* to_text(TiXmlNode* n) { return node_vt(n)->to_text(n); }
inline TiXmlDeclaration* to_declaration(TiXmlNode* n) { return node_vt(n)->to_declaration(n); }
inline TiXmlNode* clone(const TiXmlNode* n) { return node_vt(n)->clone(n); }
inline void stream_in(TiXmlNode* n, StdIStream* in, StdString* tag) { node_vt(n)->stream_in(n, in, tag); }

inline const char* node_value(const TiXmlNode* n) { return n->value.c_str(); }
inline bool base_is_white_space(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\v' || c == '\f';
}
inline void base_construct(TiXmlBase* b, const TiXmlBaseVt* vt) {
    b->vt = vt;
    b->location.row = -1;
    b->location.col = -1;
    b->userData = nullptr;
}

}
