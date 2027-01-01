// SPDX-FileCopyrightText: Copyright 2026 Eden DSMod fork
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace belmont_map_sources {
enum class Id {
  StreetsPoor,
  Cemetery,
  Catacombs,
  NotreDame,
  MainHall,
  Library,
  ClockTower,
  HallOfMirrors,
  MasterQuarter,
  Ending
};
// Pinned native asset identities only. No room positions, mask or label data.
struct SourceRecipe {
  Id id;
  std::string_view world_name, world_bundle, world_cab;
  std::int64_t world_root_id;
  std::string_view map_bundle, map_cab;
  std::int64_t map_context_id;
  std::int32_t settings_file_id, district_file_id;
  bool operator==(const SourceRecipe &) const = default;
};
inline constexpr std::array<SourceRecipe, 10> Recipes{{
    {Id::StreetsPoor, "World_Biome_01_Streets_Poor",
     "0bfb5495f10ba45495fb150dad68c24d.bundle",
     "CAB-78b393b0882399b884efe6d400c3a5dd", -629725061878729923LL,
     "2292f58db9c9bd2c41c5444a64be65c7.bundle",
     "CAB-88d9fd29421b7f4c3de59deff8f49986", 5809, 3, 13},
    {Id::Cemetery, "World_Biome_02_InnocentsCemetery",
     "bc1f48a51ae32f971f83176284759384.bundle",
     "CAB-1383fca7cba7b5ceff84004c0344b3bf", -2623367051430626653LL,
     "b611900358cb9ea3b94e91fa341542b7.bundle",
     "CAB-7aec8b1fc47b8c97933cb32206722464", 2202, 4, 12},
    {Id::Catacombs, "World_Biome_03_Catacombs",
     "d204bf63f00100fb786d06a2e27f1088.bundle",
     "CAB-0dfc2dfdb695a27f3f4a861a52945c68", 7196794280323950214LL,
     "f2c4ccab94ceaf18ac63d3bee0dbcd56.bundle",
     "CAB-f088c9f748ffe9cfb7be20102aa703d9", 5035, 2, 13},
    {Id::NotreDame, "World_Biome_05_NotreDame",
     "771c94cf17d86808f642932b98d0322e.bundle",
     "CAB-1c40b31198513cd57a96b7abd3ac961c", 8859751853795525464LL,
     "51ed362897163579452946da0e0883f7.bundle",
     "CAB-0915937ae09e3f876d3b5e289cc8dbff", 4020, 2, 16},
    {Id::MainHall, "World_Biome_06_MainHall",
     "20724d1301460f627e0b6620554f64a6.bundle",
     "CAB-3d7aa8ee6befda840c535875a17e7860", -3290765567559523130LL,
     "8d001cd235bc645d07155f50722b378a.bundle",
     "CAB-f9bacb0066b7a6c102335a66346d1717", 6554, 5, 15},
    {Id::Library, "World_Biome_08_Library",
     "0f9a1169bd8666659f20670cf921b8fd.bundle",
     "CAB-5a83f3e3846265c7d0d8659a75281650", 5638767547521059354LL,
     "9b44a370b1611de7a2c0abc26e1082a3.bundle",
     "CAB-22566ad50acdbda3c21cf0d4eca7504f", 2076, 2, 14},
    {Id::ClockTower, "World_Biome_09_ClockTower",
     "524cdf781e1029b0a51d472d1abd1790.bundle",
     "CAB-8f8bb5fc657cb8009a5c5331098ae71f", 4097717192587628094LL,
     "d77ebcdfbc51b196fa299bdec1a79192.bundle",
     "CAB-2e5efb1b003bd2d04a236a09d1238397", 3013, 2, 19},
    {Id::HallOfMirrors, "World_Biome_10_HallOfMirrors",
     "dad859bb586429067c98b72cc657de2d.bundle",
     "CAB-a4b371182cfbd28b215dd1f22eda1bfe", -6030555822247981468LL,
     "b8fcb58a34ded9a6f88a665790769b30.bundle",
     "CAB-278bd53881bd43981c770876ca5f0301", 2767, 2, 15},
    {Id::MasterQuarter, "World_Biome_11_MasterQuarter",
     "47b7a4e36e757e7696fc33641f60f1e7.bundle",
     "CAB-f30e3baa0036c2e3ad1aa0c62b61326e", -8351072320171853883LL,
     "9a056cebe3efb8eb9b4c5c1b80ad2e72.bundle",
     "CAB-4853af1ec48815a2d800263043ae41cb", 1000, 2, 16},
    {Id::Ending, "World_Biome_12_MQBadEnding",
     "46289f8d9ac83cf9452400591913d6d7.bundle",
     "CAB-c445c266dc7c7d386903b9dacb12c45f", 4198425240398769349LL,
     "7387acc8c9b421f15aac82575f07f4f4.bundle",
     "CAB-dbe21730dd2ac06e07b54ec543fcb0a8", 481, 2, 9},
}};
inline constexpr const SourceRecipe &StreetsPoor() { return Recipes.front(); }
inline const SourceRecipe *Canonical(const SourceRecipe &recipe) {
  for (const auto &known : Recipes)
    if (recipe == known)
      return &known;
  return nullptr;
}
// Candidate selection only. Call LoadForRoom to verify exact source membership.
// Unknown/gym identities are rejected without reading ROMFS.
inline const SourceRecipe *FindSourceForRoom(std::string_view room_id) {
  if (room_id.empty() || room_id.size() > 256 ||
      room_id.find('\0') != std::string_view::npos)
    return nullptr;
  for (const auto &source : Recipes)
    if (room_id.size() > source.world_name.size() + 1 &&
        room_id.starts_with(source.world_name) &&
        room_id[source.world_name.size()] == '_')
      return &source;
  return nullptr;
}
} // namespace belmont_map_sources
