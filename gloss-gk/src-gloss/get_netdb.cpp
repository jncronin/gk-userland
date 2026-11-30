#include <netdb.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>

extern "C" struct servent *getservent(void)
{
    return nullptr;
}

extern "C" struct servent *getservbyname(const char *name, const char *proto)
{
    return nullptr;
}

extern "C" struct servent *getservbyport(int port, const char *proto)
{
    return nullptr;
}

extern "C" void setservent(int stayopen)
{

}

extern "C" void endservent(void)
{

}

extern "C" int gethostname(char *name, size_t len)
{
    strncpy(name, "gk", len);
    return 0;
}

static char ntoa_buf[32];
extern "C" char *inet_ntoa(in_addr in)
{
    snprintf(ntoa_buf, 31, "%u.%u.%u.%u",
        in.s_addr & 0xff,
        (in.s_addr >> 8) & 0xff,
        (in.s_addr >> 16) & 0xff,
        (in.s_addr >> 24) & 0xff);
    return ntoa_buf;
}

extern "C" int inet_aton(const char *cp, in_addr *inp)
{
    if(!cp)
    {
        errno = EINVAL;
        return -1;
    }
    if(!inp)
    {
        errno = EINVAL;
        return -1;
    }
    unsigned int b1, b2, b3, b4;
    sscanf(cp, "%u.%u.%u.%u", &b1, &b2, &b3, &b4);

    inp->s_addr = (b1 & 0xff) |
        ((b2 & 0xff) << 8) |
        ((b3 & 0xff) << 16) |
        ((b4 & 0xff) << 24);
    return 0;
}

extern "C" int inet_pton(int af, const char *src, void *dst)
{
    if(af != AF_INET)
    {
        errno = EAFNOSUPPORT;
        return -1;
    }
    return inet_aton(src, (in_addr *)dst);
}

extern "C" const char *inet_ntop(int af, const void *src,
    char *dst, socklen_t size)
{
    if(af != AF_INET)
    {
        errno = EAFNOSUPPORT;
        return nullptr;
    }

    in_addr ina = *(in_addr *)src;

    auto nwritten = snprintf(dst, size, "%u.%u.%u.%u",
        ina.s_addr & 0xff,
        (ina.s_addr >> 8) & 0xff,
        (ina.s_addr >> 16) & 0xff,
        (ina.s_addr >> 24) & 0xff);

    if(nwritten >= size)
    {
        errno = ENOSPC;
        return nullptr;
    }

    return dst;
}

extern "C" in_addr_t inet_addr(const char *cp)
{
    in_addr ia;
    if(inet_aton(cp, &ia) == 0)
    {
        return ia.s_addr;
    }
    else
    {
        return (in_addr_t)-1;
    }
}

extern "C" hostent *gethostbyaddr(const void *addr, socklen_t len, int type)
{
    return nullptr;
}

extern "C" hostent *gethostbyname(const char *name)
{
    return nullptr;
}

extern "C" void freeaddrinfo(addrinfo *ai)
{
    // not yet implemented
}

extern "C" int getaddrinfo(const char * nodename,
           const char * servname,
           const struct addrinfo *hints,
           struct addrinfo ** res)
{
    // not yet implemented
    return EAI_NONAME;
}

extern "C" int getnameinfo(const struct sockaddr *addr,
    socklen_t addrlen,
    char *host,
    socklen_t hostlen,
    char *serv,
    socklen_t servlen,
    unsigned int flags)
{
    return EAI_NONAME;
}

const struct in6_addr in6addr_any = IN6ADDR_ANY_INIT;

extern "C" const char *gai_strerror(int ec)
{
    switch(ec)
    {
        case EAI_ADDRFAMILY:
            return "The specified network host does not have any network addresses in the requested address family.";
        case EAI_AGAIN:
            return "The name server returned a temporary failure indication. Try again later.";
        case EAI_BADFLAGS:
            return "hints.ai_flags contains invalid flags; or, hints.ai_flags included AI_CANONNAME and name was NULL.";
        case EAI_FAIL:
            return "The name server returned a permanent failure indication.";
        case EAI_FAMILY:
            return "The requested address family is not supported.";
        case EAI_MEMORY:
            return "Out of memory.";
        case EAI_NODATA:
            return "The specified network host exists, but does not have any network addresses defined.";
        case EAI_NONAME:
            return "The node or service is not known; or both node and service are NULL; or AI_NUMERICSERV was specified in hints.ai_flags and service was not a numeric port-number string.";
        case EAI_SERVICE:
            return "The requested service is not available for the requested socket type.";
        case EAI_SOCKTYPE:
            return "The requested socket type is not supported.";
        case EAI_SYSTEM:
            return "Other system error, check errno for details.";
        default:
            return "gai_strerror: unknown error code";
    }
}

extern "C" unsigned int if_nametoindex(const char *ifname)
{
    return 0;
}
