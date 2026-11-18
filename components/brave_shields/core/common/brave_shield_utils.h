// Copyright (c) 2020 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#ifndef BRAVE_COMPONENTS_BRAVE_SHIELDS_CORE_COMMON_BRAVE_SHIELD_UTILS_H_
#define BRAVE_COMPONENTS_BRAVE_SHIELDS_CORE_COMMON_BRAVE_SHIELD_UTILS_H_

#include <map>

#include "base/types/optional_ref.h"
#include "brave/components/brave_shields/core/common/shields_settings.mojom-data-view.h"
#include "components/content_settings/core/common/content_settings.h"
#include "url/origin.h"

class GURL;

namespace brave_shields {

struct ShieldsSettingCounts {
  int allow;
  int standard;
  int aggressive;
};

ContentSetting GetBraveFPContentSettingFromRules(
    const ContentSettingsForOneType& fp_rules,
    const GURL& primary_url);

ContentSetting GetBraveWebcompatContentSettingFromRules(
    const std::map<ContentSettingsType, ContentSettingsForOneType>&
        webcompat_rules,
    const GURL& primary_url,
    const ContentSettingsType content_settings_type);

ShieldsSettingCounts GetSettingCountFromRules(
    const ContentSettingsForOneType& fp_rules);

ShieldsSettingCounts GetSettingCountFromCosmeticFilteringRules(
    const ContentSettingsForOneType& fp_rules);

mojom::ContentSettingSource ConvertSettingsSource(
    const content_settings::SettingSource source);

// Returns the origin to treat as first party when applying Shields rules to a
// request. This is the top-level site that Shields settings are looked up for.
// Main frames use the request URL's origin, unless it is opaque, in which case
// the request initiator is used when there is one. Subframes and subresources
// use the top frame origin. When there is no top frame origin they use the
// request initiator, then the request URL's origin. Shields ignores
// sandboxing, so an opaque result is replaced by its precursor origin when it
// has one. An opaque top frame origin without a precursor stays opaque.
url::Origin GetFirstPartyOriginForShields(
    const GURL& request_url,
    base::optional_ref<const url::Origin> request_initiator,
    base::optional_ref<const url::Origin> top_frame_origin,
    bool is_main_frame);

}  // namespace brave_shields

#endif  // BRAVE_COMPONENTS_BRAVE_SHIELDS_CORE_COMMON_BRAVE_SHIELD_UTILS_H_
