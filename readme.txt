1. 2015/05/21 MIN
 - 지능망 통합 버전 V1.1.1.
 - INGW 연동 MSG 규격 추가
   단문 SMS MSG
   폰빌 결제 MSG
 - 폰빌 결제 서비스 채널 할당 기능 추가
2. 2015/10/13 MIN
 - 지능망 통합 버전 V1.2.1
 - 080 Lost call 이력 생성 기능 추가.
   파일: cgt_calllog.cpp,cgt_calllog.h
 - LBS 알람 조건 변경.
   Not Recv 누적수가 10개 이상 -> Not Recv 누적수가 연속 10개 이상
3. 2015/11/13 MIN
 - 지능망 통합 버전 V1.3.1
 - 특번 서비스 연동 규격 추가.
 - seq key 최대 길이 23
 - LBS 메모리 미해제 보완.

4. 2018/03/20 MIN
 - MULTI SESSION 연동 기능 개발.
 - INFE 연동 신규 규격 처리 기능 개발.
 - 080 hellopay 서비스 종료
 - 특번 호분배 및 리라우팅 서비스 종료
 - INGW 알람은 모든 세션이 끊어진 경우 발생함.
 - config 추가 
  [NEW_INGW]
  SESSION1_USE     = 1
  SESSION1_IP      = 192.1.72.101
  SESSION1_PORT    = 17000
  SESSION2_USE     = 0
  SESSION2_IP      = 192.1.72.101
  SESSION2_PORT    = 18000
  AS_ID   = 15
  AS_NAME = AS15
  ALIVE_TIMER     = 10
  ALIVE_LIMIT     = 5
  CONNECT_TIMER   = 6
  TIMEOUT_TIMER   = 10
  LBS_MSG_GAP =   5 #min.20141107

[ACC_INGW]
INGW_IP         =       192.1.72.101
INGW_PORT       =       17000
CLIENT_NAME     =       ASFP19
INGW2_IP         =      192.1.72.136  -->이원화 적용시 추가
INGW2_PORT       =       17000        -->이원화 적용시 추가
CLIENT2_NAME     =       ASFP19       -->이원화 적용시 추가
ALIVE_TIMER     =       30
ALIVE_LIMIT     =       3
INGW_THRES      =       60
  
5.2019/07/18 MIN
 - CDBI 샘플링 이력 Relay 기능 추가(2019.02.20)
  + + AS14/24,AS16/26,AS19/29 상용 적용
 - INGW 이원화 관련 MULTI SESSION 연동 기능 적용
  + AS14/24,AS16/26,AS19/29 혜화 INGW만 연동.
  + 구로 INGW 연동 일정 미정.
 - 이원화 상용 적용시 ingw_manager_bak 내에 ingw_manager.cpp ingw_manager.h 로 컴파일 및 적용 필요.
  + 이통선불 조회 외부연동 기능 이원화
  + 권용 부장 부탁으로 개발해줌.(팀장님 동의하에 진행함)

6.2022/01/10 CHUL
 - INGW VACCINEPASS 연동규격 추가 
  + 2022/01/21 AS19/29 상용적용

7.2022/01/26 CHUL
 - INGW VACCINEPASS CustName, CustNo add
 - INGW SMALLORDER  연동규격 추가 

8.2022/09/30 CHUL
 - INGW CALLPAYGW(AS15/25) 연동규격 추가
 - CDBI recovery path 날짜별 생성 기능 추가
 - CDBI recovery on/of 기능 추가
