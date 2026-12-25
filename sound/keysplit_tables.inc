@ Due to the way mks4agb (Nintendo's tool) works, key split table labels can
@ appear before the actual start of the key split table data. If you look at
@ the first keysplit table (keysplit_piano), you'll notice it's offset backwards
@ by 36 bytes. This is because the key split tables don't map instruments
@ for the entire note range (0-127)--they only map subsets, and the upper
@ and lower ranges aren't necessarily 0 or 127.
@
@ For example if a key split table maps an note range of 10-20, then the key
@ split table label will be offset 10 bytes before the actual key split data
@ begins. Therefore, the notes naturally map to the key split table without
@ any extra offset calculation.

keysplit piano, 36
	split 0, 55
	split 1, 70
	split 2, 91
	split 3, 108

keysplit strings, 36
	split 0, 69
	split 1, 81
	split 2, 108

keysplit trumpet, 36
	split 0, 66
	split 1, 84
	split 2, 108

keysplit tuba, 24
	split 0, 42
	split 1, 108

keysplit french_horn, 36
	split 0, 66
	split 1, 108

@ Diamond, Pearl and Platinum instruments

keysplit dppt_1
	split 0, 44
	split 1, 58
	split 2, 65
	split 3, 72
	split 4, 77
	split 5, 84
	split 6, 89
	split 7, 128

keysplit dppt_2
	split 0, 31
	split 1, 128

keysplit dppt_3
	split 0, 55
	split 1, 128

keysplit dppt_4
	split 0, 56
	split 1, 128

keysplit dppt_5
	split 0, 44
	split 1, 58
	split 2, 128

keysplit dppt_6
	split 0, 48
	split 1, 60
	split 2, 72
	split 3, 84
	split 4, 96
	split 5, 128

keysplit dppt_7
	split 0, 72
	split 1, 84
	split 2, 128

keysplit dppt_8
	split 0, 49
	split 1, 66
	split 2, 77
	split 3, 89
	split 4, 128

keysplit dppt_9
	split 0, 67
	split 1, 79
	split 2, 91
	split 3, 128

keysplit dppt_10
	split 0, 37
	split 1, 53
	split 2, 68
	split 3, 128

keysplit dppt_11
	split 0, 60
	split 1, 78
	split 2, 90
	split 3, 128

keysplit dppt_12
	split 0, 60
	split 1, 128

keysplit dppt_13
	split 0, 36
	split 1, 48
	split 2, 60
	split 3, 128

keysplit dppt_14
	split 0, 46
	split 1, 58
	split 2, 70
	split 3, 128

keysplit dppt_15
	split 0, 48
	split 1, 60
	split 2, 128

keysplit dppt_16
	split 0, 48
	split 1, 61
	split 2, 73
	split 3, 80
	split 4, 128

keysplit dppt_17
	split 0, 44
	split 1, 51
	split 2, 128

keysplit dppt_18
	split 0, 35
	split 1, 48
	split 2, 128

keysplit dppt_19
	split 0, 48
	split 1, 70
	split 2, 89
	split 3, 128

keysplit dppt_20
	split 0, 72
	split 1, 128

keysplit dppt_21
	split 0, 72
	split 1, 84
	split 2, 96
	split 3, 128

keysplit dppt_22
	split 0, 49
	split 1, 128

keysplit dppt_23
	split 0, 44
	split 1, 54
	split 2, 70
	split 3, 128

keysplit dppt_24
	split 0, 65
	split 1, 85
	split 2, 128

keysplit dppt_25
	split 0, 53
	split 1, 63
	split 2, 128

keysplit dppt_26
	split 0, 32
	split 1, 128

keysplit dppt_27
	split 0, 48
	split 1, 61
	split 2, 73
	split 3, 128

keysplit dppt_28
	split 0, 73
	split 1, 90
	split 2, 128

keysplit dppt_29
	split 0, 58
	split 1, 128
