#include "uart.h"
#include "led.h"
#include "uart_fsm.h"
#include "systick.h"

#define MAX_LINE_LENGTH 256u
#define TICKS_PER_LED_BLINK 5u
#define FPGA_STAGE_MIN_TICKS 10u
#define FPGA_REPLY_TIMEOUT_TICKS 40u
#define VERIFY_HOLD_TICKS 5u

typedef enum
{
	UART_STATE_READ_INPUT,
	UART_STATE_SEND_TO_FPGA,
	UART_STATE_WAIT_FOR_FPGA,
	UART_STATE_VERIFY_RESULT,
	UART_STATE_SEND_TO_HOST
} UART_State;

static char input[MAX_LINE_LENGTH];
static char output[MAX_LINE_LENGTH];
static uint32_t inputLength;
static uint32_t sendIndex;
static uint32_t outputLength;
static uint32_t replyTimeoutTicks;
static uint32_t verifyTicks;
static uint32_t blinkTicks;
static uint32_t fpgaStageTicks;
static bool inputTooLong;
static bool skipNextHostLF;
static bool verified;
static bool fpgaReplyReady;
static bool blinkOn;
static const char *failureMessage;
static UART_State state;

static bool isLetter(char value)
{
	return ((value >= 'A') && (value <= 'Z')) ||
	       ((value >= 'a') && (value <= 'z'));
}

static bool isWordSpace(char value)
{
	return (value == ' ') || (value == '\t');
}

static bool checkCapitalizedWords(const char *inputText, const char *outputText,
								  uint32_t length)
{
	uint32_t i;
	bool firstLetter = true;

	for (i = 0u; i < length; i++)
	{
		char expected = inputText[i];

		if (isWordSpace(inputText[i]))
		{
			firstLetter = true;
		}
		else if (isLetter(inputText[i]))
		{
			if (firstLetter && (expected >= 'a') && (expected <= 'z'))
			{
				expected = (char)(expected - ('a' - 'A'));
			}
			firstLetter = false;
		}
		if (outputText[i] != expected)
		{
			return false;
		}
	}
	return true;
}

static void enterState(UART_State nextState)
{
	state = nextState;
	blinkOn = true;
	blinkTicks = 0u;
	if (state == UART_STATE_SEND_TO_FPGA)
	{
		fpgaStageTicks = 0u;
	}
	NVIC_ST_CURRENT_R = 0u;

	if ((state == UART_STATE_READ_INPUT) ||
		(state == UART_STATE_SEND_TO_FPGA) ||
		(state == UART_STATE_WAIT_FOR_FPGA))
	{
		LED_SetColor((state == UART_STATE_READ_INPUT) ? LED_WHITE : LED_BLUE);
	}
	else
	{
		LED_SetColor(verified ? LED_GREEN : LED_RED);
	}
}

static bool updateBlink(void)
{
	uint8_t color;

	if ((NVIC_ST_CTRL_R & 0x00010000u) == 0u)
	{
		return false;
	}

	if ((state != UART_STATE_READ_INPUT) &&
		(state != UART_STATE_SEND_TO_FPGA) &&
		(state != UART_STATE_WAIT_FOR_FPGA))
	{
		return true;
	}

	if ((state == UART_STATE_SEND_TO_FPGA) ||
		(state == UART_STATE_WAIT_FOR_FPGA))
	{
		fpgaStageTicks++;
	}

	if (++blinkTicks >= TICKS_PER_LED_BLINK)
	{
		blinkTicks = 0u;
		blinkOn = !blinkOn;
		color = (state == UART_STATE_READ_INPUT) ? LED_WHITE : LED_BLUE;
		LED_SetColor(blinkOn ? color : 0u);
	}
	return true;
}

static void startHostReply(bool success, const char *message)
{
	verified = success;
	failureMessage = message;
	enterState(UART_STATE_SEND_TO_HOST);
}

static void finishFPGAReply(void)
{
	if (checkCapitalizedWords(input, output, inputLength))
	{
		verified = true;
		fpgaReplyReady = true;
		replyTimeoutTicks = 0u;
		verifyTicks = 0u;
		if (fpgaStageTicks >= FPGA_STAGE_MIN_TICKS)
		{
			enterState(UART_STATE_VERIFY_RESULT);
		}
	}
	else
	{
		startHostReply(false, "Verification failed\r\n");
	}
}

static void collectFPGAReply(void)
{
	uint8_t received;

	while ((outputLength < inputLength) && tryReceiveByte(&received))
	{
		output[outputLength++] = (char)received;
	}
}

static void finishHostInput(void)
{
	if (inputTooLong)
	{
		startHostReply(false, "Input too long (max 256 characters)\r\n");
		inputLength = 0u;
	}
	else if (inputLength != 0u)
	{
		sendIndex = 0u;
		outputLength = 0u;
		replyTimeoutTicks = 0u;
		fpgaReplyReady = false;
		verified = false;
		failureMessage = 0;
		enterState(UART_STATE_SEND_TO_FPGA);
	}
	inputTooLong = false;
}

bool UART_FSM_Init(uint32_t systemClockHz)
{
	if ((systemClockHz < 10u) || (systemClockHz > 167772160u))
	{
		return false;
	}

	inputLength = 0u;
	sendIndex = 0u;
	outputLength = 0u;
	replyTimeoutTicks = 0u;
	verifyTicks = 0u;
	blinkTicks = 0u;
	fpgaStageTicks = 0u;
	inputTooLong = false;
	skipNextHostLF = false;
	verified = false;
	fpgaReplyReady = false;
	failureMessage = 0;

	NVIC_ST_CTRL_R = 0u;
	NVIC_ST_RELOAD_R = (systemClockHz / 10u) - 1u;
	NVIC_ST_CURRENT_R = 0u;
	NVIC_ST_CTRL_R = 0x05u;

	enterState(UART_STATE_READ_INPUT);
	return true;
}

void UART_FSM_Run(void)
{
	bool timerTick = updateBlink();
	uint8_t received;

	switch (state)
	{
	case UART_STATE_READ_INPUT:
		if (UART0_tryReceiveByte(&received))
		{
			if (skipNextHostLF)
			{
				skipNextHostLF = false;
				if (received == '\n')
				{
					break;
				}
			}

			if ((received == '\r') || (received == '\n'))
			{
				if (received == '\r')
				{
					skipNextHostLF = true;
				}
				finishHostInput();
			}
			else if (!inputTooLong)
			{
				if (inputLength < MAX_LINE_LENGTH)
				{
					input[inputLength++] = (char)received;
				}
				else
				{
					inputTooLong = true;
				}
			}
		}
		break;

	case UART_STATE_SEND_TO_FPGA:
		if (sendIndex < inputLength)
		{
			sendByte((uint8_t)input[sendIndex++]);
			collectFPGAReply();
		}
		else
		{
			sendByte('\r');
			sendByte('\n');
			collectFPGAReply();
			enterState(UART_STATE_WAIT_FOR_FPGA);
			if (outputLength == inputLength)
			{
				finishFPGAReply();
			}
		}
		break;

	case UART_STATE_WAIT_FOR_FPGA:
		collectFPGAReply();
		if (outputLength == inputLength)
		{
			if (!fpgaReplyReady)
			{
				finishFPGAReply();
			}
			if ((state == UART_STATE_WAIT_FOR_FPGA) && fpgaReplyReady &&
				(fpgaStageTicks >= FPGA_STAGE_MIN_TICKS))
			{
				enterState(UART_STATE_VERIFY_RESULT);
			}
		}
		else if (!fpgaReplyReady && timerTick &&
				 (++replyTimeoutTicks >= FPGA_REPLY_TIMEOUT_TICKS))
		{
			startHostReply(false, "FPGA response timeout\r\n");
		}
		break;

	case UART_STATE_VERIFY_RESULT:
		if (timerTick)
		{
			if (++verifyTicks >= VERIFY_HOLD_TICKS)
			{
				enterState(UART_STATE_SEND_TO_HOST);
			}
		}
		break;

	case UART_STATE_SEND_TO_HOST:
		if (verified)
		{
			UART0_sendBuffer((const uint8_t *)output, outputLength);
			UART0_sendString("\r\n");
		}
		else
		{
			UART0_sendString(failureMessage);
		}
		while (tryReceiveByte(&received)) {}
		inputLength = 0u;
		outputLength = 0u;
		inputTooLong = false;
		enterState(UART_STATE_READ_INPUT);
		break;
	}
}