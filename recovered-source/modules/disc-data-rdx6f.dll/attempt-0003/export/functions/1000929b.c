/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000929b gap_routine_1000929b
 * Signature and identifiers may be inferred. Body: 1000929b-1000936b
 * Decompiler message: 
 */

void gap_routine_1000929b(void)

{
  if (DAT_100e069c != (undefined4 *)0x0) {
    VirtualFree((LPVOID)(DAT_100e0690 * 0x8000 + DAT_100e069c[3]),0x8000,0x4000);
    DAT_100e069c[2] = DAT_100e069c[2] | 0x80000000U >> ((byte)DAT_100e0690 & 0x1f);
    *(undefined4 *)(DAT_100e069c[4] + 0xc4 + DAT_100e0690 * 4) = 0;
    *(char *)(DAT_100e069c[4] + 0x43) = *(char *)(DAT_100e069c[4] + 0x43) + -1;
    if (*(char *)(DAT_100e069c[4] + 0x43) == '\0') {
      DAT_100e069c[1] = DAT_100e069c[1] & 0xfffffffe;
    }
    if ((DAT_100e069c[2] == -1) && (1 < DAT_100e06a0)) {
      HeapFree(DAT_100e06ac,0,(LPVOID)DAT_100e069c[4]);
      FUN_1000b7d0(DAT_100e069c,DAT_100e069c + 5,
                   (DAT_100e06a0 * 0x14 - (int)DAT_100e069c) + -0x14 + DAT_100e06a4);
      DAT_100e06a0 = DAT_100e06a0 + -1;
    }
    DAT_100e069c = (undefined4 *)0x0;
  }
  return;
}

