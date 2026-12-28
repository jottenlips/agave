open Markdown;
open Html;

let buildXmlSitemap: (string, list(page_entry)) => string =
  (siteUrl, entries) => {
    let urls =
      entries
      |> List.map(e => {
           let loc = siteUrl ++ e.url;
           let lastmod =
             switch (e.date) {
             | Some(d) => "\n    <lastmod>" ++ escapeHtml(d) ++ "</lastmod>"
             | None => ""
             };
           "  <url>\n    <loc>"
           ++ escapeHtml(loc)
           ++ "</loc>"
           ++ lastmod
           ++ "\n  </url>";
         })
      |> String.concat("\n");
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    ++ "<urlset xmlns=\"http://www.sitemaps.org/schemas/sitemap/0.9\">\n"
    ++ urls
    ++ "\n</urlset>\n";
  };

let buildRssFeed: (string, string, string, list(page_entry)) => string =
  (siteUrl, siteTitle, siteDescription, entries) => {
    let items =
      entries
      |> List.map(e => {
           let link = siteUrl ++ e.url;
           let desc =
             switch (e.pageDescription) {
             | "" => ""
             | d =>
               "      <description>"
               ++ escapeHtml(d)
               ++ "</description>\n"
             };
           let pubDate =
             switch (e.date) {
             | Some(d) => "      <pubDate>" ++ escapeHtml(d) ++ "</pubDate>\n"
             | None => ""
             };
           let author =
             switch (e.author) {
             | Some(a) =>
               "      <dc:creator>"
               ++ escapeHtml(a)
               ++ "</dc:creator>\n"
             | None => ""
             };
           "    <item>\n"
           ++ "      <title>"
           ++ escapeHtml(e.pageTitle)
           ++ "</title>\n"
           ++ "      <link>"
           ++ escapeHtml(link)
           ++ "</link>\n"
           ++ "      <guid>"
           ++ escapeHtml(link)
           ++ "</guid>\n"
           ++ desc
           ++ pubDate
           ++ author
           ++ "    </item>";
         })
      |> String.concat("\n");
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    ++ "<rss version=\"2.0\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" xmlns:atom=\"http://www.w3.org/2005/Atom\">\n"
    ++ "  <channel>\n"
    ++ "    <title>"
    ++ escapeHtml(siteTitle)
    ++ "</title>\n"
    ++ "    <link>"
    ++ escapeHtml(siteUrl)
    ++ "</link>\n"
    ++ "    <description>"
    ++ escapeHtml(siteDescription)
    ++ "</description>\n"
    ++ "    <atom:link href=\""
    ++ escapeHtml(siteUrl)
    ++ "/feed.xml\" rel=\"self\" type=\"application/rss+xml\" />\n"
    ++ items
    ++ "\n  </channel>\n"
    ++ "</rss>\n";
  };

let buildRobotsTxt: string => string =
  siteUrl => {
    let sitemapLine =
      switch (siteUrl) {
      | "" => ""
      | _ => "\nSitemap: " ++ siteUrl ++ "/sitemap.xml\n"
      };
    "User-agent: *\nAllow: /\n" ++ sitemapLine;
  };

let buildSitemapHtml: list(page_entry) => string =
  entries => {
    let jsonEntries =
      entries
      |> List.map(e =>
           "{\"url\":\""
           ++ escapeJson(e.url)
           ++ "\",\"title\":\""
           ++ escapeJson(e.pageTitle)
           ++ "\",\"description\":\""
           ++ escapeJson(e.pageDescription)
           ++ "\",\"filename\":\""
           ++ escapeJson(e.filename)
           ++ "\"}"
         )
      |> String.concat(",");
    let json = "[" ++ jsonEntries ++ "]";
    "<div id=\"sitemap-container\">"
    ++ "<input type=\"text\" id=\"sitemap-search\" placeholder=\"Search pages...\" "
    ++ "style=\"width:100%;padding:8px;margin-bottom:16px;box-sizing:border-box;font-size:16px;\" />"
    ++ "<div id=\"sitemap-results\"></div>"
    ++ "</div>"
    ++ "<script>"
    ++ "var pages = "
    ++ json
    ++ ";"
    ++ "var input = document.getElementById('sitemap-search');"
    ++ "var results = document.getElementById('sitemap-results');"
    ++ "function buildTree(items) {"
    ++ "  var root = { children: {}, pages: [] };"
    ++ "  items.forEach(function(p) {"
    ++ "    var parts = p.url.replace(/^\\/+|\\/+$/g, '').split('/').filter(function(s) { return s.length > 0; });"
    ++ "    if (parts.length === 0) {"
    ++ "      root.pages.push(p);"
    ++ "    } else {"
    ++ "      var node = root;"
    ++ "      for (var i = 0; i < parts.length - 1; i++) {"
    ++ "        if (!node.children[parts[i]]) {"
    ++ "          node.children[parts[i]] = { children: {}, pages: [], key: parts[i] };"
    ++ "        }"
    ++ "        node = node.children[parts[i]];"
    ++ "      }"
    ++ "      node.pages.push(p);"
    ++ "    }"
    ++ "  });"
    ++ "  return root;"
    ++ "}"
    ++ "function renderTree(node, container) {"
    ++ "  var ul = document.createElement('ul');"
    ++ "  ul.style.listStyle = 'none';"
    ++ "  ul.style.paddingLeft = container === results ? '0' : '20px';"
    ++ "  var sortedPages = node.pages.slice().sort(function(a, b) {"
    ++ "    return a.title.toLowerCase().localeCompare(b.title.toLowerCase());"
    ++ "  });"
    ++ "  sortedPages.forEach(function(p) {"
    ++ "    var li = document.createElement('li');"
    ++ "    li.style.marginBottom = '8px';"
    ++ "    li.innerHTML = '<a href=\"' + p.url + '\">' + p.title + '</a>' + (p.description ? '<br/><small>' + p.description + '</small>' : '');"
    ++ "    ul.appendChild(li);"
    ++ "  });"
    ++ "  var keys = Object.keys(node.children).sort(function(a, b) {"
    ++ "    var aNode = node.children[a];"
    ++ "    var bNode = node.children[b];"
    ++ "    var aLabel = aNode.pages.length > 0 ? aNode.pages[0].title : a;"
    ++ "    var bLabel = bNode.pages.length > 0 ? bNode.pages[0].title : b;"
    ++ "    return aLabel.toLowerCase().localeCompare(bLabel.toLowerCase());"
    ++ "  });"
    ++ "  keys.forEach(function(k) {"
    ++ "    var child = node.children[k];"
    ++ "    var li = document.createElement('li');"
    ++ "    li.style.marginBottom = '8px';"
    ++ "    li.style.marginTop = '12px';"
    ++ "    var label = k.charAt(0).toUpperCase() + k.slice(1).replace(/-/g, ' ');"
    ++ "    li.innerHTML = '<strong>' + label + '</strong>';"
    ++ "    ul.appendChild(li);"
    ++ "    renderTree(child, li);"
    ++ "  });"
    ++ "  container.appendChild(ul);"
    ++ "}"
    ++ "function renderFlat(items) {"
    ++ "  var ul = document.createElement('ul');"
    ++ "  ul.style.listStyle = 'none';"
    ++ "  ul.style.paddingLeft = '0';"
    ++ "  items.sort(function(a, b) {"
    ++ "    return a.title.toLowerCase().localeCompare(b.title.toLowerCase());"
    ++ "  }).forEach(function(p) {"
    ++ "    var li = document.createElement('li');"
    ++ "    li.style.marginBottom = '8px';"
    ++ "    li.innerHTML = '<a href=\"' + p.url + '\">' + p.title + '</a>' + (p.description ? '<br/><small>' + p.description + '</small>' : '');"
    ++ "    ul.appendChild(li);"
    ++ "  });"
    ++ "  results.appendChild(ul);"
    ++ "}"
    ++ "function render(filter) {"
    ++ "  var q = filter.toLowerCase();"
    ++ "  results.innerHTML = '';"
    ++ "  if (q) {"
    ++ "    var matched = pages.filter(function(p) {"
    ++ "      return p.title.toLowerCase().indexOf(q) !== -1 || p.description.toLowerCase().indexOf(q) !== -1 || p.filename.toLowerCase().indexOf(q) !== -1;"
    ++ "    });"
    ++ "    renderFlat(matched);"
    ++ "  } else {"
    ++ "    var tree = buildTree(pages);"
    ++ "    renderTree(tree, results);"
    ++ "  }"
    ++ "}"
    ++ "input.addEventListener('input', function() { render(this.value); });"
    ++ "render('');"
    ++ "</script>";
  };
