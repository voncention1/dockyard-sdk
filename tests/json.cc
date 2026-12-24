
#include <gtest/gtest.h>

#include <cdy/wrappers/json/json.hpp>

#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

using namespace CDY::utils;

// ============================================================
// Test models
// ============================================================

struct Player {
    std::string name;
    int hp = 100;
    double speed = 1.0;
    bool alive = true;
    std::optional<int> level;

    friend constexpr auto _CDY_to_json_schema(CDY::utils::json_tag<Player>) noexcept {
        using namespace CDY::utils;
        return json_schema{
            json_field("name",  &Player::name),
            json_field("hp",    &Player::hp).optional(),
            json_field("speed", &Player::speed).optional(),
            json_field("alive", &Player::alive).optional(),
            json_field("level", &Player::level)
        };
    }
};

struct Inventory {
    std::vector<int> items;
    std::map<std::string, int> quantities;

    CDY_JSON_SCHEMA_FRIEND(Inventory, items, quantities)
};

struct PrivateModel {
private:
    int secret = 42;

public:
    int get_secret() const { return secret; }

    CDY_JSON_SCHEMA_FRIEND(PrivateModel, secret)
};

struct OptionalModel {
    int required = 10;
    std::optional<std::string> optional_name;

    CDY_JSON_SCHEMA_FRIEND(OptionalModel, required, optional_name)
};

struct Inner {
    int a = 0;
    std::string s;
    CDY_JSON_SCHEMA_FRIEND(Inner, a, s)
};
struct Outer {
    int x = 7;
    Inner inner;
    std::vector<Inner> list;
    CDY_JSON_SCHEMA_FRIEND(Outer, x, inner, list)
};

// ============================================================
// Schema / Reflection
// ============================================================

TEST(JsonSchemaTest, DetectsReflectableTypes) {
    static_assert(JsonReflectable<Player>);
    static_assert(JsonReflectable<Inventory>);
    static_assert(JsonReflectable<PrivateModel>);

    static_assert(!JsonReflectable<int>);
    static_assert(!JsonReflectable<std::string>);
}

TEST(JsonSchemaTest, FieldNamesAreUnique) {
    constexpr auto schema = json_schema{
        json_field("name", &Player::name),
        json_field("hp", &Player::hp)
    };

    static_assert(json_schema_names_unique(schema));
}

TEST(JsonSchemaTest, IteratesFields) {
    Player player;
    int count = 0;

    json_for_each_field(player, [&](const auto&, auto&) {
        ++count;
    });

    EXPECT_EQ(count, 5);
}

// ============================================================
// Parsing / Document
// ============================================================

TEST(JsonDocumentTest, ParsesValidJson) {
    auto doc = json_document::from_string(
        R"({"name":"Alice","hp":90})"
    );

    ASSERT_TRUE(doc.has_value());

    EXPECT_EQ(doc->root().get_type(), json_value::type::Object);
}

TEST(JsonDocumentTest, RejectsInvalidJson) {
    auto doc = json_document::from_string(
        R"({"name": "Alice",)"
    );

    EXPECT_FALSE(doc.has_value());
}

TEST(JsonDocumentTest, SupportsComments) {
    auto doc = json_document::from_string(
        R"({
            // Player information
            "name": "Alice"
        })"
    );

    ASSERT_TRUE(doc.has_value());
    EXPECT_EQ((*doc)["name"].as<std::string_view>().value(), "Alice");
}

TEST(JsonDocumentTest, SupportsTrailingCommas) {
    auto doc = json_document::from_string(
        R"({"name":"Alice",})"
    );

    ASSERT_TRUE(doc.has_value());
}

// ============================================================
// Primitive extraction
// ============================================================

TEST(JsonValueTest, ExtractsBoolean) {
    auto doc = json_document::from_string(R"({"value":true})");

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["value"].as<bool>(), true);
}

TEST(JsonValueTest, ExtractsSignedInteger) {
    auto doc = json_document::from_string(R"({"value":-123})");

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["value"].as<int>(), -123);
}

TEST(JsonValueTest, ExtractsUnsignedInteger) {
    auto doc = json_document::from_string(R"({"value":123})");

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["value"].as<unsigned>(), 123u);
}

TEST(JsonValueTest, ExtractsFloatingPoint) {
    auto doc = json_document::from_string(R"({"value":3.14})");

    ASSERT_TRUE(doc);

    EXPECT_DOUBLE_EQ(
        (*doc)["value"].as<double>().value(),
        3.14
    );
}

TEST(JsonValueTest, ExtractsStringView) {
    auto doc = json_document::from_string(R"({"value":"hello"})");

    ASSERT_TRUE(doc);

    EXPECT_EQ(
        (*doc)["value"].as<std::string_view>().value(),
        "hello"
    );
}

TEST(JsonValueTest, RejectsTypeMismatch) {
    auto doc = json_document::from_string(R"({"value":"hello"})");

    ASSERT_TRUE(doc);

    EXPECT_FALSE((*doc)["value"].as<int>());
}

TEST(JsonValueTest, HandlesMissingKeys) {
    auto doc = json_document::from_string("{}");

    ASSERT_TRUE(doc);

    EXPECT_FALSE((*doc)["missing"].as<int>());
    EXPECT_EQ((*doc)["missing"].as_or(42), 42);
}

TEST(JsonValueTest, HandlesOutOfRangeInteger) {
    auto doc = json_document::from_string(
        R"({"value":18446744073709551615})"
    );

    ASSERT_TRUE(doc);

    EXPECT_FALSE((*doc)["value"].as<int>());
}

// ============================================================
// Array / Object traversal
// ============================================================

TEST(JsonArrayTest, SupportsIndexAccess) {
    auto doc = json_document::from_string(R"([10,20,30])");

    ASSERT_TRUE(doc);

    auto arr = doc->array();

    ASSERT_TRUE(arr);
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0].as<int>(), 10);
    EXPECT_EQ(arr[2].as<int>(), 30);
}

TEST(JsonArrayTest, SupportsRangeBasedFor) {
    auto doc = json_document::from_string(R"([1,2,3,4])");

    ASSERT_TRUE(doc);

    int sum = 0;

    for (auto value : doc->array()) {
        sum += value.as<int>().value_or(0);
    }

    EXPECT_EQ(sum, 10);
}

TEST(JsonObjectTest, SupportsKeyAccess) {
    auto doc = json_document::from_string(
        R"({"name":"Alice","hp":100})"
    );

    ASSERT_TRUE(doc);

    auto obj = doc->object();

    ASSERT_TRUE(obj);

    EXPECT_TRUE(obj.contains("name"));
    EXPECT_FALSE(obj.contains("missing"));
    EXPECT_EQ(obj["hp"].as<int>(), 100);
}

TEST(JsonObjectTest, SupportsRangeBasedFor) {
    auto doc = json_document::from_string(
        R"({"a":1,"b":2,"c":3})"
    );

    ASSERT_TRUE(doc);

    int sum = 0;

    for (const auto& entry : doc->object()) {
        sum += entry.value.as<int>().value_or(0);
    }

    EXPECT_EQ(sum, 6);
}

// ============================================================
// Schema-driven loading
// ============================================================

TEST(JsonLoadTest, LoadsReflectableStruct) {
    auto result = json_load<Player>(
        R"({
            "name": "Alice",
            "hp": 85,
            "speed": 1.5,
            "alive": true,
            "level": 10
        })"
    );

    ASSERT_TRUE(result.has_value());

    const auto& player = result.value();

    EXPECT_EQ(player.name, "Alice");
    EXPECT_EQ(player.hp, 85);
    EXPECT_DOUBLE_EQ(player.speed, 1.5);
    EXPECT_TRUE(player.alive);
    ASSERT_TRUE(player.level);
    EXPECT_EQ(*player.level, 10);
}

TEST(JsonLoadTest, HandlesOptionalFields) {
    auto result = json_load<Player>(
        R"({"name":"Bob"})"
    );

    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(result->name, "Bob");
    EXPECT_EQ(result->hp, 100);
    EXPECT_FALSE(result->level);
}

TEST(JsonLoadTest, RejectsMissingRequiredField) {
    auto result = json_load<Player>(
        R"({"hp":100})"
    );

    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(
        result.error().code,
        json_load_error::code_t::missing_field
    );
}

TEST(JsonLoadTest, RejectsWrongFieldType) {
    auto result = json_load<Player>(
        R"({"name":"Alice","hp":"not a number"})"
    );

    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(
        result.error().code,
        json_load_error::code_t::type_mismatch
    );
}

TEST(JsonLoadTest, LoadsNestedContainers) {
    auto result = json_load<Inventory>(
        R"({
            "items": [1,2,3],
            "quantities": {
                "apple": 10,
                "stone": 64
            }
        })"
    );

    ASSERT_TRUE(result.has_value());

    EXPECT_EQ(result->items.size(), 3);
    EXPECT_EQ(result->items[1], 2);
    EXPECT_EQ(result->quantities.at("apple"), 10);
    EXPECT_EQ(result->quantities.at("stone"), 64);
}

TEST(JsonLoadTest, LoadsPrivateMembers) {
    auto result = json_load<PrivateModel>(
        R"({"secret":123})"
    );

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->get_secret(), 123);
}

// ============================================================
// JSON Writer
// ============================================================

TEST(JsonWriterTest, BuildsPrimitiveObject) {
    json_document_writer writer;

    writer["name"] = "Alice";
    writer["hp"] = 100;
    writer["alive"] = true;

    auto output = writer.build();

    ASSERT_TRUE(output.has_value());

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["name"].as<std::string_view>(), "Alice");
    EXPECT_EQ((*doc)["hp"].as<int>(), 100);
    EXPECT_EQ((*doc)["alive"].as<bool>(), true);
}

TEST(JsonWriterTest, BuildsNestedObject) {
    json_document_writer writer;

    auto player = writer.object("player");

    player.set("name", "Alice");
    player.set("hp", 100);

    auto output = writer.build();

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["player"]["name"].as<std::string_view>(), "Alice");
    EXPECT_EQ((*doc)["player"]["hp"].as<int>(), 100);
}

TEST(JsonWriterTest, BuildsNestedArray) {
    json_document_writer writer;

    auto items = writer.array("items");

    items.push_back(10);
    items.push_back(20);
    items.push_back(30);

    auto output = writer.build();

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["items"].array().size(), 3);
    EXPECT_EQ((*doc)["items"][1].as<int>(), 20);
}

TEST(JsonWriterTest, BuildsNestedBuilder) {
    json_document_writer writer(json_types::object{
        {"player", json_types::object{
            {"name", "Alice"},
            {"hp", 100}
        }},
        {"items", json_types::array{10, 20, 30}}
    });

    auto output = writer.build();

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["player"]["hp"].as<int>(), 100);
    EXPECT_EQ((*doc)["items"][2].as<int>(), 30);
}

TEST(JsonWriterTest, RenamesAndErasesKeys) {
    json_document_writer writer;

    writer["old"] = 10;
    writer["remove"] = 20;

    EXPECT_TRUE(writer.rename("old", "new"));
    EXPECT_TRUE(writer.erase("remove"));

    auto output = writer.build();

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_FALSE((*doc)["old"]);
    EXPECT_FALSE((*doc)["remove"]);
    EXPECT_EQ((*doc)["new"].as<int>(), 10);
}

// ============================================================
// Reflection-driven serialization
// ============================================================

TEST(JsonDumpTest, DumpsReflectableStruct) {
    Player player{
        .name = "Alice",
        .hp = 90,
        .speed = 1.25,
        .alive = true,
        .level = 5
    };

    auto output = json_dump(player);

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["name"].as<std::string_view>(), "Alice");
    EXPECT_EQ((*doc)["hp"].as<int>(), 90);
    EXPECT_EQ((*doc)["level"].as<int>(), 5);
}

TEST(JsonDumpTest, DumpsStandardContainers) {
    std::vector<int> values{1, 2, 3};

    auto output = json_dump(values);

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ(doc->array().size(), 3);
    EXPECT_EQ((*doc)[2].as<int>(), 3);
}

TEST(JsonDumpTest, DumpsMap) {
    std::map<std::string, int> values{
        {"apple", 10},
        {"banana", 20}
    };

    auto output = json_dump(values);

    ASSERT_TRUE(output);

    auto doc = json_document::from_string(output.value());

    ASSERT_TRUE(doc);

    EXPECT_EQ((*doc)["apple"].as<int>(), 10);
    EXPECT_EQ((*doc)["banana"].as<int>(), 20);
}

TEST(JsonDumpTest, DumpsOptional) {
    std::optional<int> present = 42;
    std::optional<int> absent;

    auto first = json_dump(present);
    auto second = json_dump(absent);

    ASSERT_TRUE(first);
    ASSERT_TRUE(second);

    auto doc1 = json_document::from_string(first.value());
    auto doc2 = json_document::from_string(second.value());

    ASSERT_TRUE(doc1);
    ASSERT_TRUE(doc2);

    EXPECT_EQ(doc1->root().as<int>(), 42);
    EXPECT_EQ(doc2->root().get_type(), json_value::type::Null);
}

// ============================================================
// Round trip
// ============================================================

TEST(JsonRoundTripTest, StructRoundTrip) {
    Player original{
        .name = "Alice",
        .hp = 75,
        .speed = 2.5,
        .alive = true,
        .level = 20
    };

    auto dumped = json_dump(original);

    ASSERT_TRUE(dumped);

    auto loaded = json_load<Player>(dumped.value());

    ASSERT_TRUE(loaded);

    EXPECT_EQ(loaded->name, original.name);
    EXPECT_EQ(loaded->hp, original.hp);
    EXPECT_DOUBLE_EQ(loaded->speed, original.speed);
    EXPECT_EQ(loaded->alive, original.alive);
    EXPECT_EQ(loaded->level, original.level);
}

TEST(JsonRoundTripTest, ContainerRoundTrip) {
    std::vector<std::vector<int>> original{
        {1, 2},
        {3, 4},
        {5, 6}
    };

    auto dumped = json_dump(original);

    ASSERT_TRUE(dumped);

    auto loaded = json_load<decltype(original)>(dumped.value());

    ASSERT_TRUE(loaded);

    EXPECT_EQ(loaded.value(), original);
}

TEST(JsonSparseDumpTest, OmitsFieldsEqualToDefault) {
    auto out = json_dump_sparse(Player{.name = "Alice"});
    ASSERT_TRUE(out);
    auto doc = json_document::from_string(out.value());
    ASSERT_TRUE(doc);
    EXPECT_EQ((*doc)["name"].as<std::string_view>(), "Alice");
    auto obj = doc->object();
    EXPECT_FALSE(obj.contains("hp"));
    EXPECT_FALSE(obj.contains("speed"));
    EXPECT_FALSE(obj.contains("alive"));
    EXPECT_FALSE(obj.contains("level"));
}

// Defaults come from the struct (hp = 100, alive = true), not from T{}.
TEST(JsonSparseDumpTest, KeepsValuesThatDifferFromStructDefault) {
    auto out = json_dump_sparse(Player{.name = "A", .hp = 0, .alive = false});
    ASSERT_TRUE(out);
    auto doc = json_document::from_string(out.value());
    ASSERT_TRUE(doc);
    EXPECT_EQ((*doc)["hp"].as<int>(), 0);
    EXPECT_EQ((*doc)["alive"].as<bool>(), false);
}

TEST(JsonSparseDumpTest, AllDefaultStructIsEmptyObject) {
    auto out = json_dump_sparse(Outer{});
    ASSERT_TRUE(out);
    EXPECT_EQ(out.value(), "{}");
}

TEST(JsonSparseDumpTest, PrunesInsideNestedObjects) {
    Outer o;
    o.inner.a = 3;
    auto out = json_dump_sparse(o);
    ASSERT_TRUE(out);
    auto doc = json_document::from_string(out.value());
    ASSERT_TRUE(doc);
    EXPECT_EQ((*doc)["inner"]["a"].as<int>(), 3);
    EXPECT_FALSE((*doc)["inner"]["s"].as<std::string_view>());
    EXPECT_FALSE(doc->object().contains("x"));
}

TEST(JsonSparseDumpTest, KeepsArrayElementPositions) {
    Outer o;
    o.list.resize(2);
    o.list[1].a = 9;
    auto out = json_dump_sparse(o);
    ASSERT_TRUE(out);
    auto doc = json_document::from_string(out.value());
    ASSERT_TRUE(doc);
    ASSERT_EQ((*doc)["list"].array().size(), 2);
    EXPECT_EQ((*doc)["list"][1]["a"].as<int>(), 9);
}

TEST(JsonSparseDumpTest, RoundTripsWhenRequiredFieldsAreSet) {
    Player p{.name = "Alice", .hp = 75, .level = 3};
    auto out = json_dump_sparse(p);
    ASSERT_TRUE(out);
    auto back = json_load<Player>(out.value());
    ASSERT_TRUE(back);
    EXPECT_EQ(back->name, p.name);
    EXPECT_EQ(back->hp, 75);
    EXPECT_EQ(back->level, p.level);
}

TEST(JsonSparseDumpTest, FullDumpIsUnchanged) {
    auto out = json_dump(Player{.name = "Alice"});
    ASSERT_TRUE(out);
    auto doc = json_document::from_string(out.value());
    ASSERT_TRUE(doc);
    EXPECT_TRUE(doc->object().contains("hp"));
}