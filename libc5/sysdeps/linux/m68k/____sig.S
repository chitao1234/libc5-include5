#ifdef __ELF__
#define ____sig_restore ___sig_restore
#define ____masksig_restore ___masksig_restore
#define ___sigsetmask __sigsetmask
#define sp %SP
#endif

.globl ____sig_restore
.globl ____masksig_restore

____sig_restore:
	addql #4,sp    | signr
	rts

____masksig_restore:
	addql #4,sp	       | signr
#if defined(__PIC__) || defined(__pic__)
	bsr ___sigsetmask:PLTPC | old blocking
#else
	jbsr   ___sigsetmask   | old blocking
#endif
	addql #4,sp
	rts
