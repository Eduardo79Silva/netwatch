#include <algorithm>
#include <arpa/inet.h>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <numeric>
#include <ratio>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>

void get_ip_addr(struct addrinfo *p, char *ipstr) {
  void *addr;

  if (p->ai_family == AF_INET) {
    struct sockaddr_in *ipv4;
    ipv4 = (struct sockaddr_in *)p->ai_addr;
    addr = &(ipv4->sin_addr);
  } else {
    struct sockaddr_in6 *ipv6;
    ipv6 = (struct sockaddr_in6 *)p->ai_addr;
    addr = &(ipv6->sin6_addr);
  }

  inet_ntop(p->ai_family, addr, ipstr, sizeof ipstr);
}

int main(int argc, const char *argv[]) {
  struct addrinfo hints, *servinfo, *p;
  int rv;

  std::vector<double> latencies;

  if (argc != 3) {
    fprintf(stderr, "usage: netwatch hostname port\n");
    return 1;
  }

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  if ((rv = getaddrinfo(argv[1], argv[2], &hints, &servinfo)) != 0) {
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));
    return 1;
  }

  for (p = servinfo; p != NULL; p = p->ai_next) {

    int status;
    int sockfd;

    char ipstr[INET6_ADDRSTRLEN];
    get_ip_addr(p, ipstr);

    for (int i = 0; i < 10; i++) {
      if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) ==
          -1) {
        perror("socket");
        break;
      }

      std::chrono::steady_clock::time_point t1 =
          std::chrono::steady_clock::now();

      if ((status = connect(sockfd, p->ai_addr, p->ai_addrlen)) == -1) {
        perror("connect");
        close(sockfd);
        continue;
      }

      std::chrono::steady_clock::time_point t2 =
          std::chrono::steady_clock::now();

      std::chrono::duration<double, std::milli> time_span =
          std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(
              t2 - t1);

      latencies.push_back(time_span.count());

      printf("Connected to %s in %f milliseconds\n", ipstr, time_span.count());
      close(sockfd);
    }

    if (sockfd == -1) {
      continue;
    }

    break;
  }

  if (!latencies.empty()) {
    printf("Min: %f\n", *std::ranges::min_element(latencies));
    printf("Max: %f\n", *std::ranges::max_element(latencies));
    printf("Average: %Lf\n",
           std::accumulate(latencies.begin(), latencies.end(), 0.0l) /
               latencies.size());
  }

  if (p == NULL) {
    fprintf(stderr, "failed to connect\n");
  }

  freeaddrinfo(servinfo);
}
