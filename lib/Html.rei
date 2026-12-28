let escapeHtml: string => string;
let escapeJson: string => string;
let extractBaseTitle: string => string;
let buildMetaTags: (Markdown.metadata, string, string, string, string) => (string, string);
let addmarkdown: (string, string) => string;
let injectNav: (string, string) => string;
let injectFooter: (string, string) => string;
let injectMetaTags: (string, string, string) => string;
