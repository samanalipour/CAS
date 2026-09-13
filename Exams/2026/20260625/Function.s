guess			RN	0
secret			RN	1
guessFrequency	RN	2			
secretFrequency	RN	3
bulls			RN	4
cows			RN	5
i				RN	6
TMP1			RN	7
TMP2			RN	8
TMP3			RN	9
				AREA MY_CODE,CODE,READONLY
BullsAndCows	PROC
				EXPORT BullsAndCows
				PUSH{LR}
				
				LDR bulls,=0
				LDR cows,=0
				LDR i,=0
FOR_1			
				LSL TMP1,i,#2
				LDR TMP2,[guess,TMP1]
				LDR TMP3,[secret,TMP1]
				CMP TMP2,TMP3
				BNE	ELSE
IF
				ADD bulls,#1
				B   NEXT

ELSE
				LSL TMP1,i,#2
				LDR TMP2,[guess,TMP1]
				LDR TMP3,[secret,TMP1]
				LSL TMP1,TMP2,#2
				LDR TMP2,[guessFrequency,TMP1]
				ADD TMP2,#1
				STR TMP2,[guessFrequency,TMP1]
				
				LSL TMP1,TMP3,#2
				LDR TMP3,[secretFrequency,TMP1]
				ADD TMP3,#1
				STR TMP3,[secretFrequency,TMP1]				
				
NEXT
				ADD i,#1
				CMP i,#4
				BNE	FOR_1

				LDR i,=0
FOR_2
				LSL TMP1,i,#2
				LDR TMP2,[guessFrequency,TMP1]
				LDR TMP3,[secretFrequency,TMP1]
				CMP TMP2,TMP3
				ITE LO
				ADDLO cows,TMP2
				ADDHS cows,TMP3
				
				ADD i,#1
				CMP i,#4
				BNE	FOR_2
				
				LDR TMP1,=1
				LSL TMP1,bulls
				SUB TMP1,#1
				LSL TMP1,#4
				
				LDR TMP2,=1
				LSL TMP2,cows
				SUB TMP2,#1				
				
				ADD TMP1,TMP2
				MOV R0,TMP1
						
				POP{PC}
				ENDP
				END