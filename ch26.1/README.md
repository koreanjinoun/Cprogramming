# 실습과제1
### 매크로 함수를 왜 사용해야 하는지 설명하라.
* 코드가 적고 자주 사용하는 함수는 일반함수보다 속도 빠르게 사용 가능하다
### 매크로 함수를 동시에 사용한 예제를 인터넷에서 찾아서 실행해보고 소스코드를 자세히 설명하라.
```
#include <stdio.h>

#define MAX(A, B) (((A) > (B)) ? (A) : (B))
#define DIFF_ABS(A, B) (((A) > (B)) ? ((A) - (B)) : ((B) - (A)))

int main(void) {
    int a = 12, b = 27;
    double x = -3.5, y = 4.2;

    printf("정수 (%d, %d) 중 큰 값: %d\n", a, b, MAX(a, b));
    printf("정수 (%d, %d)의 차이(절댓값): %d\n", a, b, DIFF_ABS(a, b));

    printf("실수 (%.1f, %.1f) 중 큰 값: %.1f\n", x, y, MAX(x, y));
    printf("실수 (%.1f, %.1f)의 차이(절댓값): %.1f\n", x, y, DIFF_ABS(x, y));

    /* 연산자 우선순위 및 수식 인자 테스트 */
    printf("수식 MAX(10 + 5, 3 * 4): %d\n", MAX(10 + 5, 3 * 4));
    printf("나눗셈 결합 테스트 100 / MAX(2, 5): %d\n", 100 / MAX(2, 5));

    return 0;
}
```
* `#define MAX(A, B) (((A) > (B)) ? (A) : (B))`
  * 삼항 연산자를 이용해 두 값 중 큰 값을 반환
  * 전체 식을 괄호로 감싸 수식에서도 순서가 망가지지 않음
* `#define DIFF_ABS(A, B) (((A) > (B)) ? ((A) - (B)) : ((B) - (A)))`
  * 두 값의 차를 음수 나오지 않도록 계산
  * 전체 식을 괄호로 감싸 수식에서도 순서가 망가지지 않음
* 메인 부분에서 int a와 b 중 큰값, a-b의 절댓값을 메크로 함수로 구하여 출력
* 메인 부분에서 double x와 y 중 큰값, x-y의 절댓값을 메크로 함수로 구하여 출력
* 메크로 함수에 여러 수식을 넣어 오류 체
# 실습과제2
### 헤파일의 중복 포함문제 왜 발생하는지 설명하라.
* 여러헤더파일을 선언할때 동일한 헤더파일이 중속 선언되어 헤더파일의 중복 포함문제가 발생한다.
* 헤더파일이 중복되었는지 살펴보기에 시간이 오래걸린
### 헤더파일의 중복 포함을 방지하는 방법을 설명하라.
1. `#ifndef 메크로상수명`을 통해 메크로 상수가 정의되어있는지 판단(정의X->참)
2.  만약 정의되지 않은 것이 참이라면 `#define 메크로상수명`으로 메크로 상수를 정의한다.
3.  정의되지 않은 것이 참이므로 헤더파일 내용을 남겨놓는다.
4.  `#endif`
5.  다음부터 동일한 헤더파일 선언 시 `ifndef`에서 이미 정의되어있다고 판단(정의O->거짓)
# 실습과제3
### `#if ~#elif~ #endif` 지시자를 사용하는 구체적인 사례를 설명하라.
* 로그 레벨 제어(DEBUG / INFO / ERROR)
  * 빌드 환경이나 설정값에 따라 출력할 로그 수준을 단계별로 선택할 때 유용합니다. 예를 들어 LOG_LEVEL이3이면 상세 디버그 로그까지 남기고, 1이면 핵심 오류 메시지만 컴파일 결과물에 포함할 수 있습니다.
* 플랫폼·하드웨어 등급별 기능 분기
  * 특정 수치 상수나 버전 번호(API_VERSION, TIER_LEVEL 등)에 따라 다중 조건(else if와 유사한 전처리 분기)을 나눌 때 사용합니다.
```
#include <stdio.h>

#define LOG_LEVEL 2   /* 1: ERROR만, 2: ERROR + WARN, 3: ERROR + WARN + INFO */

int main(void) {
    int sensor_value = 85;

    printf("현재 설정된 LOG_LEVEL: %d\n", LOG_LEVEL);

#if LOG_LEVEL >= 1
    if (sensor_value > 100) {
        printf("[ERROR] 센서 값이 임계치(100)를 초과했습니다: %d\n", sensor_value);
    }
#endif

#if LOG_LEVEL == 2
    printf("[WARN] 현재 경고 단계 활성 (센서 값: %d)\n", sensor_value);
#elif LOG_LEVEL >= 3
    printf("[WARN] 현재 경고 단계 활성 (센서 값: %d)\n", sensor_value);
    printf("[INFO] 상세 진단 로그: 메모리 및 루프 상태 정상\n");
#else
    printf("[INFO] 최소 로그 모드 실행 중\n");
#endif

    return 0;
}
```
* `#define LOG_LEVEL 2`
  * 전처리기가 조건식을 평가할 기준 매크로 상수를 2로 정의
* `#if LOG_LEVEL >= 1 ... #endif`
  * 메크로 상수가 1보다 크므로 조건식이 참
  * 오류 검사 코드가 컴파일 대상에 포함됨
* `#define LOG_LEVEL 2`
  * 전처리기가 조건식을 평가할 기준 매크로 상수를 2로 정의
* `#if LOG_LEVEL == 2 ... #elif LOG_LEVEL >= 3 ... #else ... #endif`
  * LOG_LEVEL이 2이므로 #if 블록만 남고, #elif와 #else 안의 printf 문장은 전처리 단계에서 제거됨
  * 따라서 최종 실행 파일에는 불필요한 로그 출력 코드가 들어가지 않는다
# 실습과제4
### #ifdef ~ #endif 지시자를 사용하는 구체적인 사례를 설명하라.
* 디버그 모드 전용 코드 포함/제외
  * 개발 중에는 변수 상태나 중간 계산값을 출력하는 디버그 코드를 켜 두고, 배포용 빌드에서는 #define DEBUG_MODE를 주석 처리하거나 빼서 출력문과 디버그용 변수가 실제 바이너리에 포함되지 않게 할 때 자주 씁니다.
```
#include <stdio.h>

#define DEBUG_MODE   /* 값을 지정하지 않고 정의만 해도 #ifdef에서는 참으로 처리됨 */

int main(void) {
    int scores[4] = {80, 90, 75, 95};
    int sum = 0;

    for (int i = 0; i < 4; i++) {
        sum += scores[i];
#ifdef DEBUG_MODE
        printf("[DEBUG] i=%d, scores[i]=%d, 누적합=%d\n", i, scores[i], sum);
#endif
    }

    printf("총합: %d, 평균: %.2f\n", sum, sum / 4.0);

    return 0;
}
```
* `#define DEBUG_MODE`
  * #ifdef는 매크로의 값보다 정의 여부가 중요하므로 별도 값 없이 이름만 정의
* `#ifdef DEBUG_MODE ... #endif`
  * DEBUG_MODE가 정의되어 있으므로 반복문 안의 [DEBUG] 출력문이 남는다
  * 만약 #define DEBUG_MODE 줄을 주석 처리(// #define DEBUG_MODE)하면 전처리기가 #ifdef와 #endif 사이를 삭제해 최종 결과 화면에는 총합과 평균만 출력된다
