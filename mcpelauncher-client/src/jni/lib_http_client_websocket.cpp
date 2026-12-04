#include "lib_http_client_websocket.h"
#include <thread>

HttpClientWebSocket::HttpClientWebSocket(FakeJni::JLong owner) : owner(owner) {
    jvm = (void*)&FakeJni::JniEnvContext().getJniEnv().getVM();
}

HttpClientWebSocket::~HttpClientWebSocket() = default;

void HttpClientWebSocket::connect(std::shared_ptr<FakeJni::JString>, std::shared_ptr<FakeJni::JString>) {
    std::thread([=]() { sendOpened(); }).detach();
}

void HttpClientWebSocket::addHeader(std::shared_ptr<FakeJni::JString>, std::shared_ptr<FakeJni::JString>) {
}

FakeJni::JBoolean HttpClientWebSocket::sendMessage(std::shared_ptr<FakeJni::JString>) {
    return true;
}

FakeJni::JBoolean HttpClientWebSocket::sendBinaryMessage(std::shared_ptr<jnivm::ByteBuffer>) {
    return true;
}

void HttpClientWebSocket::disconnect(int) {
    connected = false;
}

void HttpClientWebSocket::sendOpened() {
    if(!connected) {
        FakeJni::LocalFrame frame(*(FakeJni::Jvm*)jvm);
        auto method = getClass().getMethod("()V", "onOpen");
        method->invoke(frame.getJniEnv(), this);
        connected = true;
    }
}

void HttpClientWebSocket::sendClosed() {
    connected = false;
    FakeJni::LocalFrame frame(*(FakeJni::Jvm*)jvm);
    auto method = getClass().getMethod("(I)V", "onClose");
    method->invoke(frame.getJniEnv(), this, 0);
}
