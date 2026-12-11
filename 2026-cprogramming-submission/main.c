#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int answer[3], input[3];
    int i, j, strike, ball, count = 0;
    int ch, valid;
    char line[100], extra;
    srand((unsigned int)time(NULL));
    // 중복되지 않는 정답 생성
    for (i = 0; i < 3; i++) {
        answer[i] = rand() % 9 + 1;
        for (j = 0; j < i; j++) {
            if (answer[i] == answer[j]) {
                i--;
                break;
            }
        }
    }
    printf("=== 숫자 야구 게임 ===\n");
    printf("1~9 사이의 서로 다른 숫자 3개를 입력하세요.\n");
    while (1) {
        printf("[%d번째 시도] 숫자 입력 : ", count + 1);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        // 입력 형식 검사
        i = 0;
        while (line[i] != '\0' && line[i] != '\n') {
            i++;
        }
        if (line[i] != '\n' && !feof(stdin)) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("잘못된 입력입니다.\n");
            continue;
        }
        if (sscanf(line, "%d %d %d %c", &input[0], &input[1], &input[2], &extra) != 3) {
            printf("잘못된 입력입니다.\n");
            continue;
        }
        // 범위와 중복 검사
        valid = 1;
        for (i = 0; i < 3; i++) {
            if (input[i] < 1 || input[i] > 9) {
                valid = 0;
            }
            for (j = 0; j < i; j++) {
                if (input[i] == input[j]) {
                    valid = 0;
                }
            }
        }
        if (valid == 0) {
            printf("1~9 사이의 서로 다른 숫자를 입력하세요.\n");
            continue;
        }
        count++;
        strike = 0;
        ball = 0;
        // 숫자와 위치를 비교하여 결과 판정
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                if (input[i] == answer[j]) {
                    if (i == j) {
                        strike++;
                    } else {
                        ball++;
                    }
                }
            }
        }
        if (strike == 3) {
            printf("3 Strike - 정답입니다!\n");
            printf("총 시도 횟수 : %d회\n", count);
            break;
        } else if (strike == 0 && ball == 0) {
            printf("Out\n");
        } else {
            printf("%d Strike, %d Ball\n", strike, ball);
        }
    }
    return 0;
}
