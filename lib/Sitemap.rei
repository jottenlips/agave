let buildSitemapHtml: list(Markdown.page_entry) => string;
let buildXmlSitemap: (string, list(Markdown.page_entry)) => string;
let buildRssFeed: (string, string, string, list(Markdown.page_entry)) => string;
let buildRobotsTxt: string => string;
