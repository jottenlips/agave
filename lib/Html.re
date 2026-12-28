open Markdown;

let escapeHtml: string => string =
  s =>
    s
    |> Str.global_replace(Str.regexp("&"), "&amp;")
    |> Str.global_replace(Str.regexp("\""), "&quot;")
    |> Str.global_replace(Str.regexp("<"), "&lt;")
    |> Str.global_replace(Str.regexp(">"), "&gt;");

let escapeJson: string => string =
  s =>
    s
    |> Str.global_replace(Str.regexp("\\\\"), "\\\\\\\\")
    |> Str.global_replace(Str.regexp("\""), "\\\\\"")
    |> Str.global_replace(Str.regexp("\n"), "\\\\n")
    |> Str.global_replace(Str.regexp("\r"), "\\\\r");

let titleRegex = Str.regexp("<title>\\([^<]*\\)</title>");

let extractBaseTitle: string => string =
  basehtml =>
    try({
      let _ = Str.search_forward(titleRegex, basehtml, 0);
      Str.matched_group(1, basehtml);
    }) {
    | Not_found => "Agave Site"
    };

let buildMetaTags: (metadata, string, string, string, string) => (string, string) =
  (meta, markdown, basehtml, urlPath, siteUrl) => {
    let baseTitle = extractBaseTitle(basehtml);
    let pageTitle =
      switch (meta.title) {
      | Some(t) => t
      | None =>
        switch (extractFirstHeading(markdown)) {
        | Some(h) => h
        | None => baseTitle
        }
      };
    let description =
      switch (meta.description) {
      | Some(d) => Some(d)
      | None => extractFirstParagraph(markdown)
      };
    let image =
      switch (meta.image) {
      | Some(i) => Some(i)
      | None => extractFirstImage(markdown)
      };
    let canonicalUrl =
      switch (meta.canonical) {
      | Some(c) => c
      | None =>
        switch (siteUrl) {
        | "" => urlPath
        | _ => siteUrl ++ urlPath
        }
      };
    let fullImageUrl =
      switch (image) {
      | Some(i) when siteUrl != "" && String.length(i) > 0 && i.[0] == '/' =>
        Some(siteUrl ++ i)
      | other => other
      };
    let tags = ref("");
    tags :=
      tags^
      ++ "\n    <link rel=\"canonical\" href=\""
      ++ escapeHtml(canonicalUrl)
      ++ "\" />"
      ++ "\n    <meta property=\"og:title\" content=\""
      ++ escapeHtml(pageTitle)
      ++ "\" />"
      ++ "\n    <meta property=\"og:type\" content=\"website\" />"
      ++ "\n    <meta property=\"og:url\" content=\""
      ++ escapeHtml(canonicalUrl)
      ++ "\" />"
      ++ "\n    <meta name=\"twitter:title\" content=\""
      ++ escapeHtml(pageTitle)
      ++ "\" />";
    switch (description) {
    | Some(d) =>
      tags :=
        tags^
        ++ "\n    <meta name=\"description\" content=\""
        ++ escapeHtml(d)
        ++ "\" />"
        ++ "\n    <meta property=\"og:description\" content=\""
        ++ escapeHtml(d)
        ++ "\" />"
        ++ "\n    <meta name=\"twitter:description\" content=\""
        ++ escapeHtml(d)
        ++ "\" />"
    | None => ()
    };
    switch (fullImageUrl) {
    | Some(i) =>
      tags :=
        tags^
        ++ "\n    <meta property=\"og:image\" content=\""
        ++ escapeHtml(i)
        ++ "\" />"
        ++ "\n    <meta name=\"twitter:image\" content=\""
        ++ escapeHtml(i)
        ++ "\" />"
        ++ "\n    <meta name=\"twitter:card\" content=\"summary_large_image\" />"
    | None =>
      tags :=
        tags^
        ++ "\n    <meta name=\"twitter:card\" content=\"summary\" />"
    };
    switch (meta.author) {
    | Some(a) =>
      tags :=
        tags^
        ++ "\n    <meta name=\"author\" content=\""
        ++ escapeHtml(a)
        ++ "\" />"
    | None => ()
    };
    let descriptionJson =
      switch (description) {
      | Some(d) => ",\"description\":\"" ++ escapeJson(d) ++ "\""
      | None => ""
      };
    let authorJson =
      switch (meta.author) {
      | Some(a) =>
        ",\"author\":{\"@type\":\"Person\",\"name\":\"" ++ escapeJson(a) ++ "\"}"
      | None => ""
      };
    let dateJson =
      switch (meta.date) {
      | Some(d) =>
        ",\"datePublished\":\"" ++ escapeJson(d) ++ "\""
      | None => ""
      };
    let imageJson =
      switch (fullImageUrl) {
      | Some(i) => ",\"image\":\"" ++ escapeJson(i) ++ "\""
      | None => ""
      };
    tags :=
      tags^
      ++ "\n    <script type=\"application/ld+json\">"
      ++ "{\"@context\":\"https://schema.org\""
      ++ ",\"@type\":\"WebPage\""
      ++ ",\"name\":\"" ++ escapeJson(pageTitle) ++ "\""
      ++ ",\"url\":\"" ++ escapeJson(canonicalUrl) ++ "\""
      ++ descriptionJson
      ++ authorJson
      ++ dateJson
      ++ imageJson
      ++ "}"
      ++ "</script>";
    (pageTitle, tags^);
  };

let containerRegex = Str.regexp({|<div class="container">|});
let bodyRegex = Str.regexp("<body[^>]*>");

let injectNav: (string, string) => string =
  (template, navHtml) =>
    switch (navHtml) {
    | "" => template
    | _ =>
      try({
        let _ = Str.search_forward(containerRegex, template, 0);
        Str.replace_first(
          containerRegex,
          {|<div class="container">|} ++ "\n      " ++ navHtml,
          template,
        );
      }) {
      | Not_found =>
        try({
          let _ = Str.search_forward(bodyRegex, template, 0);
          let bodyTag = Str.matched_string(template);
          Str.replace_first(bodyRegex, bodyTag ++ "\n  " ++ navHtml, template);
        }) {
        | Not_found => template
        }
      }
    };

let footerCloseRegex = Str.regexp("</footer>");
let containerCloseStr = "      </div>\n    </div>\n  </body>";
let bodyCloseRegex = Str.regexp("</body>");

let injectFooter: (string, string) => string =
  (template, footerHtml) =>
    switch (footerHtml) {
    | "" => template
    | _ =>
      try({
        let _ = Str.search_forward(footerCloseRegex, template, 0);
        Str.replace_first(footerCloseRegex, "\n    " ++ footerHtml ++ "\n  </footer>", template);
      }) {
      | Not_found =>
        try({
          let re = Str.regexp_string(containerCloseStr);
          let _ = Str.search_forward(re, template, 0);
          Str.replace_first(
            re,
            "      </div>\n      <footer>\n        " ++ footerHtml ++ "\n      </footer>\n    </div>\n  </body>",
            template,
          );
        }) {
        | Not_found =>
          try({
            let _ = Str.search_forward(bodyCloseRegex, template, 0);
            Str.replace_first(bodyCloseRegex, "  <footer>\n    " ++ footerHtml ++ "\n  </footer>\n</body>", template);
          }) {
          | Not_found => template
          }
        }
      }
    };

let regexmarkdown = Str.regexp("<!-- MARKDOWN -->");

let addmarkdown: (string, string) => string =
  (template, content) => Str.replace_first(regexmarkdown, content, template);

let headCloseRegex = Str.regexp("</head>");

let injectMetaTags: (string, string, string) => string =
  (html, pageTitle, metaTags) => {
    let withTitle =
      Str.global_replace(
        titleRegex,
        "<title>" ++ escapeHtml(pageTitle) ++ "</title>",
        html,
      );
    Str.replace_first(
      headCloseRegex,
      metaTags ++ "\n  </head>",
      withTitle,
    );
  };
