@title Markdown Tips and Tricks
@description Power user tips for writing great content in Agave
@date 2024-02-01

# Markdown Tips and Tricks

Get the most out of your Agave markdown files.

## Headings Structure

Use `#` for the page title, `##` for sections, and `###` for subsections. Agave will automatically extract the first heading for meta tags if you don't specify `@title`.

## SEO Shorthand

Agave supports these shorthand tags at the top of your markdown files:

```
@title My Page Title
@description A brief description of this page
@image /images/hero.jpg
@date 2024-01-15
@author Your Name
@canonical https://example.com/my-page/
```

These generate Open Graph, Twitter Card, canonical URL, JSON-LD structured data, and author meta tags automatically.

## Code Blocks

Wrap code in triple backticks for syntax highlighting:

```javascript
const greeting = "Hello from Agave!";
console.log(greeting);
```

## Lists

Both ordered and unordered lists work great:

- Bullet points with `-`
- Nested items supported
  - Like this one

1. Numbered lists
2. Auto-increment
3. Easy to maintain

## Links and Images

Standard markdown links and images are fully supported. Use relative paths for internal links to keep your site portable.
