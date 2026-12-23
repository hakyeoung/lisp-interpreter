작품 제목
(이름)
2026-12-20

1. 개요 (SYNOPSIS)

---

LAB 에서 구현한 LISP 기반 언어에서 참/거짓 값, 조건문, 함수(lambda), 벡터를 추가한
인터프리터입니다. Flex와 Bison으로 프로그램을 읽고, C로 작성한
eval-apply 인터프리터가 실행합니다.

추가한 기능:

- 부호 있는 정수와 사칙연산 + - \* /
- 참/거짓 리터럴 #t, #f
- 비교 연산자 < > <= >= == !=
- 논리 연산자 ! && || (&&와 ||는 단락 평가를 합니다)
- 조건문 if, cond (else 지원)
- 함수 lambda, 재귀, 클로저, 고차 함수
- 벡터 (Clojure 참고): vector, vref, vlen
- 모든 내장 연산에 대해 실행 중 타입 검사와 인자 개수 검사

2. 파일 구성 (FILES)

---

Makefile 빌드 스크립트
token.l 어휘 분석기 (Flex 입력 파일)
parse.y 구문 분석기 (Bison 입력 파일). AST를 만들고 식마다 실행합니다
data.h/c 자료형 정의 (정수, 참/거짓, 기호, 쌍, 클로저, 벡터 등)
env.h/c 환경: 변수 이름과 값을 저장하는 표 (상위 환경 연결 포함)
eval.h/c 평가기: eval, apply, 특수 형식 (=, quote, if, cond, &&, ||, lambda)
bop.h/c 내장 연산 (산술, 비교, !, car/cdr/cons, 벡터)
main.c 시작점: 내장 연산을 등록하고, 입력 파일을 열고, 구문 분석을 시작합니다
Testfile/ 테스트 프로그램
test1.txt 조건문과 논리 연산 (if, cond, 단락 평가)
test2.txt 함수 (재귀, 고차 함수)
test3.txt 벡터 (합계, 최댓값, 2차원 벡터)
test4.txt 오류 처리 (타입, 인자 개수, 인덱스 범위, 0으로 나누기)

3. 빌드 방법 (HOW TO BUILD)

---

필요한 도구: gcc, make, flex, bison

MSYS2 (MSYS 환경):
pacman -S gcc make flex bison
make

Ubuntu:
sudo apt install gcc make flex bison
make

테스트한 환경:

- Ubuntu 20.04.6 LTS (WSL2): gcc 9.4.0, flex 2.6.4, bison 3.5.1
- MSYS2 (MSYS 환경)

빌드로 생성된 파일 삭제:
make clean

4. 실행 방법 (HOW TO EXECUTE)

---

프로그램 파일 실행:
./main Testfile/test1.txt

직접 입력해서 실행 (입력을 마치려면 Ctrl+D, Windows에서는 Ctrl+Z 후 Enter):
./main

최상위 식의 값이 한 줄에 하나씩 출력됩니다.
변수 정의 (= 이름 값)는 아무것도 출력하지 않습니다.
오류는 표준 오류(stderr)로 출력되며, 다음 식부터 실행을 계속합니다.

실행 예:
$ ./main Testfile/test2.txt
3628800
81

5. 참고 사항 (REMARKS)

---

- 논리 연산자와 조건에는 #t와 #f만 쓸 수 있습니다. 정수를 참/거짓으로 취급하지 않습니다.
- ==와 !=는 정수끼리만 비교합니다.
- cond에서 맞는 조건이 없고 else도 없으면 결과값이 없습니다.
- 벡터는 크기가 고정되어 있으며, 원소로 다른 벡터를 포함한 모든 값을 넣을 수 있습니다.
