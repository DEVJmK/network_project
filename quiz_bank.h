#ifndef QUIZ_BANK_H
#define QUIZ_BANK_H

/*
 * Project: Multi-threading 기반 온라인 OX 퀴즈 게임
 * Base code: Lab7 multi-threading chat server/client source code
 * AI assistance: 코드 구조 설계, OX 게임 로직 구성, 주석 작성 과정에서 생성형 AI의 도움을 받았음.
 * Thread structure: 기존 Lab7 소스의 pthread_create, pthread_join, pthread_detach, mutex 구조를 유지하여 구현함.
 */

/*
 * 본 파일의 OX 문제는 네모두 작업 폴더 내 "네트워크 필기.md" 의 내용에만 근거하여 작성하였다.
 * (외부 지식/검색으로 만든 문제 없음)
 * 출제 범위: transport layer, process 간 통신, port/socket, TCP/UDP,
 *           multiplexing/demultiplexing, checksum, RDT, GBN/SR,
 *           TCP sequence/ACK, 3-way handshake, flow/congestion control,
 *           client-server 동작 순서(socket/bind/listen/accept/connect)
 */

typedef struct {
    char question[256];     // 문제 본문
    char answer;            // 정답: 'O' 또는 'X'
    char explanation[256];  // 해설
} Quiz;

/* AI 도움: 네트워크 필기 내용을 OX 문제 형태로 정리하는 과정에서 도움을 받았음. */
static Quiz quiz_bank[] = {
    {
        "Transport Layer는 process 간 논리적 통신을 제공한다. (O/X)",
        'O',
        "Transport Layer는 서로 다른 host의 process 사이 통신을 담당한다."
    },
    {
        "Network Layer는 process 간 logical communication을 담당한다. (O/X)",
        'X',
        "Network Layer는 host 간 logical communication을 담당한다."
    },
    {
        "Transport Layer에서 다루는 데이터 단위는 segment이다. (O/X)",
        'O',
        "Application message에 TCP/UDP header가 붙으면 segment가 된다."
    },
    {
        "Segment는 Application message와 TCP/UDP header로 구성된다. (O/X)",
        'O',
        "Transport Layer는 message에 header를 붙여 segment를 만든다."
    },
    {
        "MSS는 Transport Layer가 만들 수 있는 segment의 최대 크기이다. (O/X)",
        'O',
        "MSS보다 큰 message는 여러 segment로 쪼개진다."
    },
    {
        "MSS에 따른 segmentation은 Network Layer의 fragmentation과 같다. (O/X)",
        'X',
        "MSS segmentation은 Transport Layer 동작이고 fragmentation과 구분된다."
    },
    {
        "TCP는 segment가 순서대로 도착하지 않아도 in-order delivery를 제공한다. (O/X)",
        'O',
        "TCP receiver는 순서를 다시 맞춰 application에 전달한다."
    },
    {
        "UDP는 out-of-order segment를 순서대로 맞춰준다. (O/X)",
        'X',
        "UDP는 in-order delivery를 제공하지 않는다."
    },
    {
        "TCP는 reliable transmission을 제공한다. (O/X)",
        'O',
        "TCP는 신뢰성 있는 전송을 제공한다."
    },
    {
        "UDP는 reliable delivery를 보장한다. (O/X)",
        'X',
        "UDP는 reliable delivery를 보장하지 않는다."
    },
    {
        "TCP는 connection setup이 필요하다. (O/X)",
        'O',
        "TCP는 데이터를 주고받기 전에 connection을 맺는다."
    },
    {
        "UDP는 connection setup 없이 데이터를 보낸다. (O/X)",
        'O',
        "UDP에는 TCP 같은 handshaking 과정이 없다."
    },
    {
        "TCP는 flow control과 congestion control을 모두 제공한다. (O/X)",
        'O',
        "TCP는 receiver와 network 상황을 모두 고려한다."
    },
    {
        "UDP는 flow control을 제공하지만 congestion control은 제공하지 않는다. (O/X)",
        'X',
        "UDP는 flow control과 congestion control을 모두 제공하지 않는다."
    },
    {
        "Congestion control은 router가 직접 TCP 기능을 수행해서 구현된다. (O/X)",
        'X',
        "TCP 기능은 end system의 Transport Layer에서 동작한다."
    },
    {
        "Congestion은 라우터 큐가 넘쳐 packet drop이 발생하는 상황과 관련된다. (O/X)",
        'O',
        "라우터에 트래픽이 몰리면 queue overflow와 packet drop이 생긴다."
    },
    {
        "Flow control은 receiver가 감당할 만큼 sender 속도를 조절하는 기능이다. (O/X)",
        'O',
        "receiver buffer overflow를 막기 위해 sender 속도를 조절한다."
    },
    {
        "packet switching은 delay와 bandwidth를 항상 보장한다. (O/X)",
        'X',
        "packet switching은 자원을 공유하므로 delay와 bandwidth를 보장하지 못한다."
    },
    {
        "circuit switching은 미리 전용 자원을 잡아두는 방식이다. (O/X)",
        'O',
        "전용 자원을 잡기 때문에 delay나 bandwidth 보장이 가능하다."
    },
    {
        "TCP와 UDP는 packet switching 환경에서 delay와 bandwidth를 보장한다. (O/X)",
        'X',
        "TCP/UDP도 packet switching의 한계로 delay와 bandwidth를 보장하지 못한다."
    },
    {
        "Network Layer는 IP address를 사용해 목적지 host까지 전달한다. (O/X)",
        'O',
        "Network Layer의 대표 주소 정보는 IP address이다."
    },
    {
        "Transport Layer는 port number로 host 내부 process/socket을 식별한다. (O/X)",
        'O',
        "port number는 목적지 host 내부의 socket/process 식별에 사용된다."
    },
    {
        "IP address만 있으면 목적지 process까지 정확히 전달할 수 있다. (O/X)",
        'X',
        "목적지 process 식별에는 IP address와 port number가 모두 필요하다."
    },
    {
        "well-known port number는 대표 서비스용으로 약속된 port number이다. (O/X)",
        'O',
        "HTTP 80처럼 사람들이 약속해 둔 대표 포트가 well-known port이다."
    },
    {
        "port number는 process가 만든 socket interface에 할당된다. (O/X)",
        'O',
        "port number는 process 자체보다 socket interface와 관련된다."
    },
    {
        "하나의 process는 반드시 socket을 하나만 가져야 한다. (O/X)",
        'X',
        "하나의 process가 여러 socket을 가질 수도 있다."
    },
    {
        "Multiplexing은 sender 측에서 여러 socket의 data를 받아 header를 붙이는 기능이다. (O/X)",
        'O',
        "Transport Layer가 여러 socket의 데이터를 공통 처리한다."
    },
    {
        "Demultiplexing은 receiver 측에서 segment를 올바른 socket으로 전달하는 기능이다. (O/X)",
        'O',
        "header 정보를 보고 correct socket으로 전달한다."
    },
    {
        "UDP demultiplexing은 destination port number를 기준으로 socket을 선택한다. (O/X)",
        'O',
        "UDP는 connectionless라 destination port를 주로 확인한다."
    },
    {
        "UDP에서는 destination port가 같아도 source IP가 다르면 다른 socket으로 전달된다. (O/X)",
        'X',
        "UDP는 destination port가 같으면 같은 socket으로 전달될 수 있다."
    },
    {
        "TCP demultiplexing은 4-tuple을 이용해 connection/socket을 식별한다. (O/X)",
        'O',
        "source IP, source port, destination IP, destination port를 사용한다."
    },
    {
        "TCP에서는 destination port 하나만으로 connection을 완전히 구분한다. (O/X)",
        'X',
        "TCP는 connection-oriented라 4-tuple로 구분한다."
    },
    {
        "UDP는 packet loss 처리를 직접 제공하지 않는다. (O/X)",
        'O',
        "UDP는 packet loss, out-of-order, reliable delivery를 처리하지 않는다."
    },
    {
        "UDP는 delay-sensitive한 real-time service에 적합할 수 있다. (O/X)",
        'O',
        "connection setup이 없고 header overhead가 작기 때문이다."
    },
    {
        "UDP header는 source port, destination port, length, checksum 필드로 구성된다. (O/X)",
        'O',
        "UDP header는 4개의 16-bit field로 구성된다."
    },
    {
        "UDP header의 length 필드는 UDP header를 제외한 payload 길이만 나타낸다. (O/X)",
        'X',
        "length는 UDP header와 payload 전체 길이를 의미한다."
    },
    {
        "UDP checksum의 목적은 전송 중 bit error를 감지하는 것이다. (O/X)",
        'O',
        "checksum은 flipped bits 같은 error를 detect하기 위한 값이다."
    },
    {
        "UDP checksum 계산 시 데이터를 16bit word 단위로 나누어 더한다. (O/X)",
        'O',
        "16bit word들을 더하고 carry는 wraparound 처리한다."
    },
    {
        "checksum 계산에서 carryout은 버리고 무시한다. (O/X)",
        'X',
        "carryout은 result에 다시 더하는 wraparound를 수행한다."
    },
    {
        "UDP checksum은 최종 sum에 1의 보수를 취해 만든다. (O/X)",
        'O',
        "bit를 반전한 값이 checksum field에 들어간다."
    },
    {
        "receiver가 계산한 checksum과 header checksum이 다르면 bit error가 있다. (O/X)",
        'O',
        "값이 다르면 error가 있는 것이 확실하다."
    },
    {
        "checksum 값이 같으면 bit error가 전혀 없음을 100% 보장한다. (O/X)",
        'X',
        "여러 bit error가 우연히 같은 checksum을 만들 수 있다."
    },
    {
        "RDT는 unreliable channel 위에서도 신뢰성 있게 보이게 하는 프로토콜이다. (O/X)",
        'O',
        "RDT는 error와 loss를 처리해 application 입장에서 신뢰성 있게 보이게 한다."
    },
    {
        "RDT의 목표는 bit error와 packet loss를 물리적으로 없애는 것이다. (O/X)",
        'X',
        "RDT는 문제가 생겨도 최종 결과가 정상처럼 보이도록 처리한다."
    },
    {
        "RDT 1.0은 underlying channel이 perfectly reliable하다고 가정한다. (O/X)",
        'O',
        "RDT 1.0은 bit error와 packet loss가 없다고 가정한다."
    },
    {
        "RDT 1.0에는 ACK, 재전송, timer가 반드시 필요하다. (O/X)",
        'X',
        "완벽히 신뢰 가능한 채널을 가정하므로 그런 기능이 필요 없다."
    },
    {
        "RDT 2.0은 bit error 해결을 위해 checksum을 사용한다. (O/X)",
        'O',
        "RDT 2.0은 checksum으로 error detection을 수행한다."
    },
    {
        "RDT 2.0은 ACK와 NAK를 feedback message로 사용한다. (O/X)",
        'O',
        "ACK는 정상 수신, NAK는 error 발생을 알린다."
    },
    {
        "RDT 2.0은 Stop-and-Wait 방식으로 동작한다. (O/X)",
        'O',
        "패킷 하나를 보내고 feedback을 받은 뒤 다음 패킷으로 넘어간다."
    },
    {
        "Stop-and-Wait은 link utilization이 높아서 실제 TCP에 그대로 적합하다. (O/X)",
        'X',
        "ACK를 기다리는 시간이 길어 utilization이 낮다."
    },
    {
        "RDT 2.0에서는 ACK/NAK 자체가 손상될 수 있는 문제가 있다. (O/X)",
        'O',
        "feedback이 깨지면 duplicate packet 문제가 발생할 수 있다."
    },
    {
        "RDT 2.1은 duplicate packet 구분을 위해 sequence number를 도입한다. (O/X)",
        'O',
        "sequence number로 새 패킷과 중복 패킷을 구분한다."
    },
    {
        "Stop-and-Wait에서는 한 번에 여러 패킷을 보내므로 1비트 seq number로 부족하다. (O/X)",
        'X',
        "Stop-and-Wait은 한 번에 하나만 보내므로 1비트 seq number로 충분하다."
    },
    {
        "RDT 2.2는 NAK를 없애고 ACK만으로 동작하도록 개선한다. (O/X)",
        'O',
        "duplicate ACK를 NAK처럼 처리해 control message를 단순화한다."
    },
    {
        "RDT 2.2는 packet loss까지 완전히 처리하기 위해 timer를 도입한다. (O/X)",
        'X',
        "timer를 도입해 packet loss를 처리하는 것은 RDT 3.0이다."
    },
    {
        "RDT 3.0은 packet loss 처리를 위해 timer를 사용한다. (O/X)",
        'O',
        "정해진 시간 안에 ACK가 오지 않으면 재전송한다."
    },
    {
        "timer가 너무 짧으면 불필요한 재전송이 발생할 수 있다. (O/X)",
        'O',
        "ACK가 오는 중인데 premature timeout이 발생할 수 있다."
    },
    {
        "timer가 너무 길면 packet loss 복구가 늦어진다. (O/X)",
        'O',
        "timeout이 늦게 발생하므로 재전송도 늦어진다."
    },
    {
        "ACK가 loss되면 sender는 packet loss인지 ACK loss인지 구분하기 어렵다. (O/X)",
        'O',
        "sender는 timeout 후 같은 packet을 재전송하면 된다."
    },
    {
        "premature timeout은 신뢰성 자체를 깨뜨리지만 재전송은 줄인다. (O/X)",
        'X',
        "신뢰성은 깨지지 않지만 불필요한 재전송으로 성능이 낭비된다."
    },
    {
        "실제 TCP는 Stop-and-Wait 대신 pipelining으로 성능을 높인다. (O/X)",
        'O',
        "TCP는 여러 segment를 in-flight 상태로 둘 수 있다."
    },
    {
        "RTT는 데이터를 보내고 그 ACK가 돌아오는 데 걸리는 왕복 시간이다. (O/X)",
        'O',
        "RTT는 Round Trip Time, 즉 왕복 지연 시간이다."
    },
    {
        "Transmission Delay는 신호가 매체를 따라 이동하는 데 걸리는 시간이다. (O/X)",
        'X',
        "Transmission Delay는 packet을 link에 밀어 넣는 시간이다."
    },
    {
        "Propagation Delay는 신호가 케이블이나 무선 매체를 따라 이동하는 시간이다. (O/X)",
        'O',
        "Propagation Delay는 전파 자체가 이동하는 데 걸리는 시간이다."
    },
    {
        "Pipelining은 ACK를 받기 전에도 여러 packet을 보낸다. (O/X)",
        'O',
        "in-flight packet을 늘려 utilization을 높인다."
    },
    {
        "Pipelining을 하면 sequence number와 buffering이 필요해진다. (O/X)",
        'O',
        "여러 packet을 동시에 보내므로 순서와 저장 문제가 생긴다."
    },
    {
        "Go-Back-N은 window 범위 안에서 pipelining을 사용한다. (O/X)",
        'O',
        "window 안의 packet들을 ACK 없이 보낼 수 있다."
    },
    {
        "GBN에서 window size는 한 번에 in-flight로 둘 수 있는 packet 수이다. (O/X)",
        'O',
        "window size N이면 ACK 없이 N개까지 보낼 수 있다."
    },
    {
        "GBN에서는 ACK를 받을 때마다 sliding window가 오른쪽으로 이동할 수 있다. (O/X)",
        'O',
        "ACK된 범위만큼 window가 오른쪽으로 sliding된다."
    },
    {
        "GBN의 ACK n은 n번까지 in-order로 잘 받았다는 cumulative ACK이다. (O/X)",
        'O',
        "GBN에서 ACK n은 n번까지 순서대로 받았다는 의미이다."
    },
    {
        "GBN은 각 packet마다 별도의 timer를 둔다. (O/X)",
        'X',
        "GBN은 가장 오래된 in-flight packet 기준으로 timer 하나를 둔다."
    },
    {
        "GBN에서 timer가 expire되면 window 안의 모든 packet을 재전송한다. (O/X)",
        'O',
        "손실된 하나만이 아니라 window 안 packet들을 다시 보낸다."
    },
    {
        "GBN에서 sequence number space는 window size N 이상이면 충분하다. (O/X)",
        'X',
        "GBN은 최소 N+1 이상의 sequence number space가 필요하다."
    },
    {
        "GBN에서 3bit sequence number라면 sequence number 공간은 8개이다. (O/X)",
        'O',
        "k비트 sequence number 공간은 2^k개이다."
    },
    {
        "GBN receiver는 out-of-order packet을 application layer로 바로 올려도 된다. (O/X)",
        'X',
        "in-order 보장을 위해 out-of-order packet을 바로 올리면 안 된다."
    },
    {
        "GBN receiver는 out-of-order packet을 discard하거나 buffering할 수 있다. (O/X)",
        'O',
        "discard와 buffering은 구현 이슈이다."
    },
    {
        "Selective Repeat은 손실된 packet만 선택적으로 재전송한다. (O/X)",
        'O',
        "SR은 잘 도착한 packet은 다시 보내지 않는다."
    },
    {
        "Selective Repeat은 GBN보다 재전송 낭비를 줄이기 위한 방식이다. (O/X)",
        'O',
        "loss된 packet만 재전송해 불필요한 반복 전송을 줄인다."
    },
    {
        "Selective Repeat은 모든 packet에 대해 하나의 공통 timer만 사용한다. (O/X)",
        'X',
        "SR은 각 packet마다 individual timer가 필요하다."
    },
    {
        "Selective Repeat은 individual ACK를 사용한다. (O/X)",
        'O',
        "ACK 1은 1번 packet을 받았다는 식으로 개별 ACK를 쓴다."
    },
    {
        "Selective Repeat에서는 out-of-order packet을 반드시 buffering해야 한다. (O/X)",
        'O',
        "순서가 완성될 때까지 보관해야 한다."
    },
    {
        "Selective Repeat에서 window size가 N이면 sequence number range는 최소 2N이어야 한다. (O/X)",
        'O',
        "old duplicate과 new packet 혼동을 막기 위해 2N이 필요하다."
    },
    {
        "TCP connection 하나는 point-to-point 1:1 연결이다. (O/X)",
        'O',
        "하나의 TCP connection은 하나의 sender와 receiver 사이 연결이다."
    },
    {
        "TCP는 reliable, in-order byte stream을 제공한다. (O/X)",
        'O',
        "TCP는 byte stream을 순서대로 application에 전달한다."
    },
    {
        "TCP sequence number는 segment 번호를 기준으로 한다. (O/X)",
        'X',
        "TCP sequence number는 segment 안 첫 byte의 byte number이다."
    },
    {
        "TCP에서 ACK n은 n-1까지 받았고 n번 byte를 기대한다는 뜻이다. (O/X)",
        'O',
        "TCP cumulative ACK은 next expected byte number를 의미한다."
    },
    {
        "TCP는 full duplex라 양방향 데이터를 하나의 connection으로 주고받을 수 있다. (O/X)",
        'O',
        "양쪽 모두 sender이면서 receiver가 될 수 있다."
    },
    {
        "TCP에서 MSS보다 큰 데이터는 TCP segment 여러 개로 나뉠 수 있다. (O/X)",
        'O',
        "TCP는 큰 application data를 MSS 기준으로 나눠 보낸다."
    },
    {
        "TCP header의 기본 크기는 20byte이고 option이 있으면 더 커질 수 있다. (O/X)",
        'O',
        "Header Length field가 필요한 이유도 option 때문에 크기가 변할 수 있어서이다."
    },
    {
        "TCP header의 source/destination port는 multiplexing과 demultiplexing에 사용된다. (O/X)",
        'O',
        "어느 process에서 왔고 어느 process로 갈지 구분한다."
    },
    {
        "TCP ACK segment는 항상 application data를 포함해야 한다. (O/X)",
        'X',
        "ACK segment는 data 없이 header만 보낼 수 있다."
    },
    {
        "ACK과 data를 한 segment에 같이 실어 보내는 것을 piggybacking이라 한다. (O/X)",
        'O',
        "payload와 ACK number를 한 TCP segment에 같이 보낼 수 있다."
    },
    {
        "TCP sequence number는 항상 0부터 시작해야 한다. (O/X)",
        'X',
        "실제 TCP는 보안상 sequence number를 랜덤하게 시작할 수 있다."
    },
    {
        "TCP initial sequence number는 3-way handshake 과정에서 교환된다. (O/X)",
        'O',
        "양방향 byte stream의 시작 번호를 handshake에서 교환한다."
    },
    {
        "TCP의 3-way handshake는 데이터 전송 전에 connection을 맺는 절차이다. (O/X)",
        'O',
        "TCP는 handshaking으로 필요한 상태를 초기화한다."
    },
    {
        "3-way handshake의 첫 segment는 SYN segment이다. (O/X)",
        'O',
        "Client가 SYN flag를 세팅해 connection 시작을 요청한다."
    },
    {
        "3-way handshake의 두 번째 segment는 SYN과 ACK을 함께 포함한다. (O/X)",
        'O',
        "Server는 SYN을 받고 SYN+ACK으로 응답한다."
    },
    {
        "3-way handshake의 세 번째 단계에서 client는 최종 ACK을 보낸다. (O/X)",
        'O',
        "Client가 server의 SYN을 받았다는 ACK을 보내면 연결된다."
    },
    {
        "Client가 connect()를 호출하면 내부적으로 TCP 3-way handshake가 시작된다. (O/X)",
        'O',
        "클라이언트의 connect()는 TCP 연결 설정을 유발한다."
    },
    {
        "TCP server는 일반적으로 socket(), bind(), listen(), accept() 순서로 동작한다. (O/X)",
        'O',
        "server는 socket 생성 후 주소 bind, listen, accept 순서로 진행한다."
    },
    {
        "TCP client는 서버처럼 반드시 bind(), listen(), accept()를 호출해야 한다. (O/X)",
        'X',
        "client는 socket() 후 connect()를 호출하는 구조이다."
    },
    {
        "TCP connection 종료에는 FIN flag가 사용된다. (O/X)",
        'O',
        "접속 종료를 원할 때 FIN bit가 1인 segment를 보낸다."
    },
    {
        "FIN을 보낸 쪽은 더 이상 send하지 못하지만 당분간 receive는 가능하다. (O/X)",
        'O',
        "상대가 아직 보낼 데이터가 있을 수 있기 때문이다."
    },
    {
        "TIME_WAIT은 마지막 ACK 후 지연 segment나 ACK loss에 대비하는 시간적 버퍼이다. (O/X)",
        'O',
        "늦게 오는 control message나 data를 고려해 일정 시간 기다린다."
    },
    {
        "TCP 연결 종료 절차는 3-way handshake와 완전히 같은 절차이다. (O/X)",
        'X',
        "연결 설정은 3-way handshake이고 종료는 FIN/ACK 기반 절차이다."
    },
    {
        "TCP retransmission 조건에는 timeout과 3 duplicate ACKs가 있다. (O/X)",
        'O',
        "timer expire 또는 triple duplicate ACK로 loss를 판단할 수 있다."
    },
    {
        "Fast Retransmit은 timeout까지 기다리지 않고 loss를 판단할 수 있게 한다. (O/X)",
        'O',
        "3 duplicate ACKs가 오면 빠르게 재전송한다."
    },
    {
        "duplicate ACK 한두 개만으로도 TCP는 즉시 loss로 확정한다. (O/X)",
        'X',
        "한두 개는 지연이나 순서 뒤바뀜일 수 있어 보통 세 개를 기준으로 한다."
    },
    {
        "TCP timer는 가장 오래된 in-flight segment를 기준으로 설정된다. (O/X)",
        'O',
        "window 안에서 가장 왼쪽의 unACKed segment가 기준이다."
    },
    {
        "TCP는 GBN처럼 loss가 나면 항상 window 전체를 재전송한다. (O/X)",
        'X',
        "필기에서는 TCP가 손실된 segment만 재전송하도록 구현된다고 정리했다."
    },
    {
        "Delayed ACK은 여러 ACK를 누적해 한 번에 보낼 수 있게 하는 기법이다. (O/X)",
        'O',
        "잠깐 기다렸다가 가능하면 cumulative ACK을 한 번에 보낸다."
    },
    {
        "Delayed ACK은 TCP에서 반드시 구현해야 하는 mandatory 기법이다. (O/X)",
        'X',
        "필기에서는 mandatory가 아니라 option이라고 정리했다."
    },
    {
        "TCP timeout value는 고정값 하나로 정하는 것이 현실적으로 어렵다. (O/X)",
        'O',
        "RTT가 네트워크 상황에 따라 계속 변하기 때문이다."
    },
    {
        "SampleRTT는 데이터를 보내고 ACK가 돌아오기까지 걸린 시간을 측정한 값이다. (O/X)",
        'O',
        "하나의 전송에 대해 측정한 RTT 값이다."
    },
    {
        "EstimatedRTT는 여러 SampleRTT를 더 smooth하게 만든 값이다. (O/X)",
        'O',
        "EWMA 방식으로 최근 값에 더 비중을 둘 수 있다."
    },
    {
        "EWMA는 오래된 측정값일수록 영향력이 커지는 평균 방식이다. (O/X)",
        'X',
        "EWMA는 예전 값으로 갈수록 영향력이 작아진다."
    },
    {
        "TimeoutInterval은 EstimatedRTT와 DevRTT를 고려해 정한다. (O/X)",
        'O',
        "필기에서는 EstimatedRTT + 4*DevRTT 형태로 정리했다."
    },
    {
        "DevRTT는 SampleRTT가 EstimatedRTT에서 얼마나 벗어나는지 나타낸다. (O/X)",
        'O',
        "RTT variation을 반영하기 위한 편차 값이다."
    },
    {
        "TCP Flow Control은 receiver buffer overflow를 막기 위한 기법이다. (O/X)",
        'O',
        "sender가 receiver의 가용 버퍼 공간에 맞춰 전송량을 조절한다."
    },
    {
        "receiver buffer가 비어 있으면 application의 read()는 기본적으로 blocking될 수 있다. (O/X)",
        'O',
        "TCP가 버퍼에 데이터를 넣어줄 때까지 기다릴 수 있다."
    },
    {
        "TCP receiver는 receive window field에 free buffer space를 알릴 수 있다. (O/X)",
        'O',
        "rwnd field에 남은 receive buffer 공간을 advertise한다."
    },
    {
        "sender는 unACKed in-flight data가 rwnd를 넘지 않도록 제한한다. (O/X)",
        'O',
        "이를 통해 receive buffer overflow를 방지한다."
    },
    {
        "rwnd는 connection이 맺어진 뒤 고정되어 변하지 않는다. (O/X)",
        'X',
        "receiver buffer 상황에 따라 rwnd 값은 동적으로 변한다."
    },
    {
        "TCP는 full duplex이므로 양쪽 모두 receive window 정보를 보낼 수 있다. (O/X)",
        'O',
        "양쪽 모두 receiver 역할을 할 수 있기 때문이다."
    },
    {
        "rwnd가 0이면 sender는 전송을 멈출 수 있다. (O/X)",
        'O',
        "receiver buffer에 공간이 없다는 의미이므로 전송을 제한한다."
    },
    {
        "zero window 이후 sender는 probing segment로 window 상태를 확인할 수 있다. (O/X)",
        'O',
        "주기적인 probe를 통해 새 rwnd 값을 확인할 수 있다."
    },
    {
        "Congestion Control은 receiver buffer만 고려해 sender rate를 조절한다. (O/X)",
        'X',
        "Congestion Control은 경로상 router buffer와 network congestion을 고려한다."
    },
    {
        "TCP는 ACK가 오지 않으면 loss로 보고 congestion 신호로 해석할 수 있다. (O/X)",
        'O',
        "loss를 router overflow에 의한 congestion 신호로 가정한다."
    },
    {
        "ACK가 안 오는 원인은 항상 congestion뿐이다. (O/X)",
        'X',
        "bit error 때문에 ACK가 안 오는 경우도 가능하다."
    },
    {
        "오늘날 TCP는 보통 ACK가 안 오면 congestion이라고 가정한다. (O/X)",
        'O',
        "현대 인터넷은 bit error에 강하므로 loss를 congestion으로 본다."
    },
    {
        "TCP의 congestion window를 cwnd라고 한다. (O/X)",
        'O',
        "cwnd는 congestion control 문맥의 sliding window이다."
    },
    {
        "rwnd는 receiver window이고 cwnd는 congestion window이다. (O/X)",
        'O',
        "rwnd는 receiver buffer, cwnd는 network congestion 기준이다."
    },
    {
        "sender-side window는 최종적으로 minimum {cwnd, rwnd}로 결정된다. (O/X)",
        'O',
        "flow control과 congestion control 제한을 모두 만족해야 한다."
    },
    {
        "TCP rate는 대략 cwnd/RTT에 비례한다. (O/X)",
        'O',
        "cwnd가 크고 RTT가 작을수록 rate가 커진다."
    },
    {
        "같은 cwnd라도 RTT가 커지면 TCP rate는 낮아질 수 있다. (O/X)",
        'O',
        "ACK가 늦게 와서 window sliding이 느려진다."
    },
    {
        "TCP congestion control의 기본 패턴은 loss 전까지 rate를 올리고 loss 후 줄이는 것이다. (O/X)",
        'O',
        "그래프가 톱니 모양으로 나타날 수 있다."
    },
    {
        "Slow Start는 처음부터 매우 큰 cwnd로 시작한다. (O/X)",
        'X',
        "Slow Start는 보통 1 MSS처럼 작은 값에서 시작한다."
    },
    {
        "Slow Start에서는 cwnd가 매 RTT마다 대략 2배씩 증가한다. (O/X)",
        'O',
        "ACK마다 cwnd를 증가시켜 RTT 단위로 exponential increase가 된다."
    },
    {
        "Slow Start는 이름처럼 증가 속도가 항상 느리다는 뜻이다. (O/X)",
        'X',
        "처음 값이 작을 뿐 증가 방식은 exponential이다."
    },
    {
        "ssthresh에 도달하면 Slow Start에서 Congestion Avoidance로 넘어간다. (O/X)",
        'O',
        "ssthresh 이후에는 더 조심스럽게 증가한다."
    },
    {
        "Congestion Avoidance에서는 cwnd가 linear하게 증가한다. (O/X)",
        'O',
        "ACK마다 1/cwnd 정도 증가해 전체적으로 선형 증가한다."
    },
    {
        "오리지널 TCP에서 loss가 발생하면 ssthresh는 cwnd의 절반으로 설정될 수 있다. (O/X)",
        'O',
        "loss 시점 cwnd/2를 ssthresh로 설정한다고 정리했다."
    },
    {
        "timeout이 발생하면 TCP Reno에서도 cwnd를 1 MSS로 줄이고 Slow Start로 간다. (O/X)",
        'O',
        "timeout은 심각한 congestion으로 보고 cwnd를 크게 줄인다."
    },
    {
        "TCP Tahoe는 timeout과 3 duplicate ACK을 구분하지 않고 cwnd를 1로 줄인다. (O/X)",
        'O',
        "Tahoe는 loss 감지 시 slow start로 돌아가는 방식이다."
    },
    {
        "TCP Reno는 timeout과 3 duplicate ACK을 구분해 처리한다. (O/X)",
        'O',
        "3 duplicate ACK이면 Fast Recovery를 적용한다."
    },
    {
        "Fast Recovery는 3 duplicate ACK이 왔을 때 동작한다. (O/X)",
        'O',
        "timeout보다 덜 심각한 loss로 보고 빠른 복구를 수행한다."
    },
    {
        "Fast Recovery 진입 시 ssthresh는 cwnd의 절반으로 설정된다. (O/X)",
        'O',
        "Reno에서는 먼저 ssthresh = cwnd/2로 줄인다."
    },
    {
        "Fast Recovery 진입 시 cwnd는 보통 ssthresh + 3으로 설정된다. (O/X)",
        'O',
        "3개의 duplicate ACK을 임시 credit으로 인정하기 때문이다."
    },
    {
        "Fast Recovery 중 추가 duplicate ACK이 오면 cwnd는 1씩 증가할 수 있다. (O/X)",
        'O',
        "in-flight 유지용 임시 credit으로 cwnd를 inflate한다."
    },
    {
        "Fast Recovery 중 duplicate ACK이 오면 window의 왼쪽 경계가 sliding된다. (O/X)",
        'X',
        "missing segment 때문에 window는 sliding되지 않고 cwnd만 증가한다."
    },
    {
        "Fast Recovery는 new ACK이 오면 종료된다. (O/X)",
        'O',
        "missing segment가 해결되었다고 보고 Fast Recovery를 빠져나간다."
    },
    {
        "Fast Recovery 종료 시 cwnd는 ssthresh로 세팅된다. (O/X)",
        'O',
        "임시 credit으로 커진 cwnd를 그대로 쓰지 않는다."
    },
    {
        "Fast Recovery에서 빠져나오면 보통 Congestion Avoidance로 복귀한다. (O/X)",
        'O',
        "어디서 들어갔든 new ACK 후 Congestion Avoidance로 돌아간다."
    }
};

#define QUIZ_NUM ((int)(sizeof(quiz_bank) / sizeof(quiz_bank[0])))  // 총 문제 수

#endif
