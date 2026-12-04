#include "xal_webview_factory.h"
#include "xal_webview_cli.h"

std::unique_ptr<XalWebView> XalWebViewFactory::createXalWebView() {
    return std::unique_ptr<XalWebView>(new XalWebViewCli());
}
