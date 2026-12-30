#pragma once
// Changing the loader without restarting the console. The new copy asks the old one to step aside; the old one
// stops its work, puts the kernel channel at rest and sleeps for good: it never ends, so nothing of it is torn down.
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define HANDOVER_ASK "RELEVO1\n"
enum { HANDOVER_LETTERS = 8, HANDOVER_HEAR_MS = 300, HANDOVER_BYE_MS = 3000 };
#ifndef HANDOVER_REPLY_MS
#define HANDOVER_REPLY_MS 30000
#endif
enum { TAKEN_NO, TAKEN_YES, TAKEN_GAME, TAKEN_OLD };

static void handover_wait(int s, int ms) {
    const struct timeval t = {ms / 1000, ms % 1000 * 1000};
    fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) & ~O_NONBLOCK);
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t);
}
static int handover_asked(int s) {
    char text[HANDOVER_LETTERS];
    size_t got = 0;
    handover_wait(s, HANDOVER_HEAR_MS);
    for (ssize_t r; got < sizeof text && (r = recv(s, text + got, sizeof text - got, 0)) > 0;) got += (size_t)r;
    return got == sizeof text && !memcmp(text, HANDOVER_ASK, sizeof text);
}
static int handover_there(int s) {
    char c;
    const ssize_t r = recv(s, &c, 1, MSG_PEEK | MSG_DONTWAIT);
    return r > 0 || (r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK));
}
static void handover_say(int s, char what) { send(s, &what, 1, 0); }
// The new copy closes first, so that the old one leaves nothing waiting on the port.
static void handover_bye(int s) {
    char c;
    handover_wait(s, HANDOVER_BYE_MS);
    while (recv(s, &c, 1, 0) > 0) {}
    close(s);
}
static int handover_ask(int s) {
    char c = 0;
    if (send(s, HANDOVER_ASK, HANDOVER_LETTERS, 0) != HANDOVER_LETTERS) return TAKEN_OLD;
    handover_wait(s, HANDOVER_REPLY_MS);
    const ssize_t r = recv(s, &c, 1, 0);
    if (r == 1) return c == 'Y' ? TAKEN_YES : c == 'G' ? TAKEN_GAME : TAKEN_NO;
    return !r || errno == ECONNRESET ? TAKEN_OLD : TAKEN_NO;
}
