// Copyright (c) 2026 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "brave/components/brave_shields/core/common/brave_shield_utils.h"

#include <optional>

#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"
#include "url/origin.h"

namespace brave_shields {

TEST(BraveShieldUtilsTest, GetFirstPartyOriginForShieldsMainFrame) {
  const GURL url("https://example.com/page");
  const url::Origin url_origin = url::Origin::Create(url);
  const url::Origin top_frame_origin =
      url::Origin::Create(GURL("https://top-frame.example"));

  EXPECT_EQ(url_origin,
            GetFirstPartyOriginForShields(url, std::nullopt, std::nullopt,
                                          /*is_main_frame=*/true));

  // The initiator is ignored, even if it is opaque.
  EXPECT_EQ(url_origin,
            GetFirstPartyOriginForShields(
                url, url::Origin::Create(GURL("https://initiator.example")),
                std::nullopt,
                /*is_main_frame=*/true));
  EXPECT_EQ(url_origin,
            GetFirstPartyOriginForShields(url, url::Origin(), std::nullopt,
                                          /*is_main_frame=*/true));

  // The top frame origin is ignored, since it is the previous document's.
  EXPECT_EQ(url_origin,
            GetFirstPartyOriginForShields(url, std::nullopt, top_frame_origin,
                                          /*is_main_frame=*/true));
}

TEST(BraveShieldUtilsTest,
     GetFirstPartyOriginForShieldsOpaqueMainFrameUsesInitiator) {
  const GURL url("data:text/html,hello");
  const url::Origin initiator =
      url::Origin::Create(GURL("https://initiator.example"));

  EXPECT_EQ(initiator,
            GetFirstPartyOriginForShields(url, initiator, std::nullopt,
                                          /*is_main_frame=*/true));

  // Without an initiator, the opaque request URL origin is used.
  EXPECT_TRUE(GetFirstPartyOriginForShields(url, std::nullopt, std::nullopt,
                                            /*is_main_frame=*/true)
                  .opaque());
}

TEST(BraveShieldUtilsTest, GetFirstPartyOriginForShieldsNotMainFrame) {
  const GURL url("https://example.com/frame");
  const url::Origin initiator =
      url::Origin::Create(GURL("https://initiator.example"));
  const url::Origin top_frame_origin =
      url::Origin::Create(GURL("https://top-frame.example"));

  // Uses the top frame origin, even when the initiator is a different
  // subframe.
  EXPECT_EQ(top_frame_origin,
            GetFirstPartyOriginForShields(url, initiator, top_frame_origin,
                                          /*is_main_frame=*/false));
  EXPECT_EQ(top_frame_origin,
            GetFirstPartyOriginForShields(url, std::nullopt, top_frame_origin,
                                          /*is_main_frame=*/false));

  // Without a top frame origin, falls back to the initiator, then the request
  // URL.
  EXPECT_EQ(initiator,
            GetFirstPartyOriginForShields(url, initiator, std::nullopt,
                                          /*is_main_frame=*/false));
  EXPECT_EQ(url::Origin::Create(url),
            GetFirstPartyOriginForShields(url, std::nullopt, std::nullopt,
                                          /*is_main_frame=*/false));
}

// Sandboxed documents have an opaque origin, but Shields uses the origin it
// was derived from.
TEST(BraveShieldUtilsTest, GetFirstPartyOriginForShieldsSandboxedTopFrame) {
  const url::Origin a_com = url::Origin::Create(GURL("https://a.com"));
  const url::Origin sandboxed = a_com.DeriveNewOpaqueOrigin();
  ASSERT_TRUE(sandboxed.opaque());

  EXPECT_EQ(a_com, GetFirstPartyOriginForShields(GURL("https://b.com/frame"),
                                                 sandboxed, sandboxed,
                                                 /*is_main_frame=*/false));
  EXPECT_EQ(a_com, GetFirstPartyOriginForShields(
                       GURL("https://a.com/script.js"), std::nullopt, sandboxed,
                       /*is_main_frame=*/false));
}

TEST(BraveShieldUtilsTest, GetFirstPartyOriginForShieldsSandboxedInitiator) {
  const url::Origin a_com = url::Origin::Create(GURL("https://a.com"));
  const url::Origin sandboxed = a_com.DeriveNewOpaqueOrigin();
  ASSERT_TRUE(sandboxed.opaque());

  // Without a top frame origin, the initiator's precursor is used.
  EXPECT_EQ(a_com, GetFirstPartyOriginForShields(GURL("https://b.com/frame"),
                                                 sandboxed, std::nullopt,
                                                 /*is_main_frame=*/false));

  // A main frame with an opaque request URL origin also uses the initiator's
  // precursor.
  EXPECT_EQ(a_com, GetFirstPartyOriginForShields(GURL("data:text/html,hello"),
                                                 sandboxed, std::nullopt,
                                                 /*is_main_frame=*/true));

  // A main frame with a regular request URL still ignores the initiator.
  EXPECT_EQ(url::Origin::Create(GURL("https://b.com")),
            GetFirstPartyOriginForShields(GURL("https://b.com/page"), sandboxed,
                                          std::nullopt,
                                          /*is_main_frame=*/true));
}

TEST(BraveShieldUtilsTest,
     GetFirstPartyOriginForShieldsOpaqueWithoutPrecursor) {
  const url::Origin initiator = url::Origin::Create(GURL("https://b.com"));

  // An opaque top frame origin without a precursor stays opaque, and does not
  // fall back to the initiator.
  EXPECT_TRUE(GetFirstPartyOriginForShields(GURL("https://b.com/script.js"),
                                            initiator, url::Origin(),
                                            /*is_main_frame=*/false)
                  .opaque());
  EXPECT_TRUE(GetFirstPartyOriginForShields(GURL("https://a.com/frame"),
                                            url::Origin(), std::nullopt,
                                            /*is_main_frame=*/false)
                  .opaque());
  EXPECT_TRUE(GetFirstPartyOriginForShields(GURL("data:text/html,hello"),
                                            std::nullopt, std::nullopt,
                                            /*is_main_frame=*/true)
                  .opaque());
}

}  // namespace brave_shields
