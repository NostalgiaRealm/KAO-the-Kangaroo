/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000930b gap_routine_1000930b
 * Signature and identifiers may be inferred. Body: 1000930b-100093db
 * Decompiler message: 
 */

void gap_routine_1000930b(void)

{
  if (DAT_100e067c != (undefined4 *)0x0) {
    VirtualFree((LPVOID)(DAT_100e0670 * 0x8000 + DAT_100e067c[3]),0x8000,0x4000);
    DAT_100e067c[2] = DAT_100e067c[2] | 0x80000000U >> ((byte)DAT_100e0670 & 0x1f);
    *(undefined4 *)(DAT_100e067c[4] + 0xc4 + DAT_100e0670 * 4) = 0;
    *(char *)(DAT_100e067c[4] + 0x43) = *(char *)(DAT_100e067c[4] + 0x43) + -1;
    if (*(char *)(DAT_100e067c[4] + 0x43) == '\0') {
      DAT_100e067c[1] = DAT_100e067c[1] & 0xfffffffe;
    }
    if ((DAT_100e067c[2] == -1) && (1 < DAT_100e0680)) {
      HeapFree(DAT_100e068c,0,(LPVOID)DAT_100e067c[4]);
      FUN_1000b840(DAT_100e067c,DAT_100e067c + 5,
                   (DAT_100e0680 * 0x14 - (int)DAT_100e067c) + -0x14 + DAT_100e0684);
      DAT_100e0680 = DAT_100e0680 + -1;
    }
    DAT_100e067c = (undefined4 *)0x0;
  }
  return;
}

