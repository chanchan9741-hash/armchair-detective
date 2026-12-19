@echo off
setlocal
chcp 65001 >nul
title 안락의자 탐정 루시엔 : AI 엔진 (DeepSeek-R1) 자동 설치
color 0b

echo ============================================================================
echo   안락의자 탐정 루시엔 : 생성형 AI 엔진 [DeepSeek-R1:8B] 자동 설치 마법사
echo ============================================================================
echo.
echo   * 본 스크립트는 게임 내 '루시엔 실시간 AI 심층 추리' 기능을 활성화하기 위해
echo     Ollama 런타임 및 DeepSeek-R1:8B 추론 모델을 자동으로 준비합니다.
echo.
echo   * 권장 사양: 외장 그래픽카드 또는 고성능 CPU
echo   * 필요 저장공간: 약 5.0 GB
echo.
echo   [참고] AI를 설치하지 않아도 게임 내 내장 논리 엔진으로 100퍼센트 정상 플레이 가능합니다.
echo ============================================================================
echo.

set "PATH=%LOCALAPPDATA%\Programs\Ollama;%PATH%"

REM ----------------------------------------------------------------------------
REM 1단계: Ollama 런타임 확인 및 자동 설치
REM ----------------------------------------------------------------------------
where ollama >nul 2>nul
if %ERRORLEVEL% equ 0 goto OLLAMA_FOUND

if exist "%LOCALAPPDATA%\Programs\Ollama\ollama.exe" goto OLLAMA_FOUND

if exist "%~dp0OllamaSetup.exe" (
    echo [1/3] 폴더 내 로컬 설치 파일[OllamaSetup.exe]을 사용합니다.
    echo       Ollama 설치 프로그램을 시작합니다. 설치 완료 후 다음 단계로 이어집니다...
    start /wait "" "%~dp0OllamaSetup.exe"
    timeout /t 3 /nobreak >nul
) else (
    echo [1/3] Ollama 런타임이 설치되어 있지 않습니다.
    echo       최신 공식 설치 파일[OllamaSetup.exe]을 다운로드합니다...
    echo.
    set "INSTALLER_PATH=%TEMP%\OllamaSetup.exe"
    curl.exe -# -L -o "%INSTALLER_PATH%" "https://ollama.com/download/OllamaSetup.exe"
    if not exist "%INSTALLER_PATH%" goto DOWNLOAD_FAILED
    echo.
    echo       Ollama 설치 프로그램을 시작합니다. 설치 완료 후 다음 단계로 이어집니다...
    start /wait "" "%INSTALLER_PATH%"
    del "%INSTALLER_PATH%" 2>nul
    timeout /t 3 /nobreak >nul
)

where ollama >nul 2>nul
if %ERRORLEVEL% equ 0 goto OLLAMA_FOUND

if exist "%LOCALAPPDATA%\Programs\Ollama\ollama.exe" (
    set "PATH=%LOCALAPPDATA%\Programs\Ollama;%PATH%"
    goto OLLAMA_FOUND
)

echo.
echo [안내] Ollama 설치가 완료되지 않았거나 경로 등록 대기 중입니다.
echo        설치가 완료된 후 본 배치 파일을 다시 실행해 주세요.
echo.
goto EXIT_PAUSE

:OLLAMA_FOUND
echo [1/3] Ollama 실행 환경이 확인되었습니다.
echo.

REM ----------------------------------------------------------------------------
REM 2단계: 백그라운드 서비스(ollama serve) 확인
REM ----------------------------------------------------------------------------
echo [2/3] Ollama 백그라운드 서버 연결 점검 중...
curl.exe -s http://localhost:11434 >nul 2>nul
if %ERRORLEVEL% equ 0 goto SERVER_READY

echo       Ollama 서버 기동 중 [ollama serve]...
start "" /b ollama serve >nul 2>nul
timeout /t 3 /nobreak >nul

:SERVER_READY
echo       Ollama 서버 연결 완료.
echo.

REM ----------------------------------------------------------------------------
REM 3단계: DeepSeek-R1:8B 모델 확인 및 다운로드
REM ----------------------------------------------------------------------------
echo [3/3] DeepSeek-R1:8B 추론 모델 점검 중...
ollama list 2>nul | findstr /i "deepseek-r1:8b" >nul 2>nul
if %ERRORLEVEL% equ 0 goto MODEL_READY

echo       DeepSeek-R1:8B 모델을 다운로드합니다 [약 4.9 GB]...
echo       인터넷 속도에 따라 수 분 정도 소요될 수 있습니다.
echo.
ollama pull deepseek-r1:8b
if %ERRORLEVEL% neq 0 goto PULL_FAILED

:MODEL_READY
echo       DeepSeek-R1:8B 모델 준비 완료!
echo.
echo ============================================================================
echo   AI 엔진 및 DeepSeek-R1 모델 설정이 성공적으로 완료되었습니다!
echo.
echo   이제 'chair_sherlock.exe' 또는 'run.bat'를 실행하시면
echo   루시엔의 실시간 생성형 AI 추리 모드가 활성화됩니다.
echo ============================================================================
echo.
goto EXIT_PAUSE

:DOWNLOAD_FAILED
echo.
echo [오류] Ollama 설치 파일 다운로드에 실패했습니다.
echo        인터넷 연결을 확인하거나 https://ollama.com 에서 직접 설치해 주세요.
echo.
goto EXIT_PAUSE

:PULL_FAILED
echo.
echo [경고] 모델 다운로드 중 일시적인 네트워크 오류가 발생했습니다.
echo        'AI_설치하기.bat'를 다시 실행해 주시면 이어서 다운로드됩니다.
echo.
goto EXIT_PAUSE

:EXIT_PAUSE
pause
