/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008bf7 FUN_10008bf7
 * Signature and identifiers may be inferred. Body: 10008bf7-10008c67
 * Decompiler message: 
 */

undefined4 FUN_10008bf7(void)

{
  VirtualFree(DAT_10017cb8,0,0x8000);
  VirtualFree(DAT_10017f18,0,0x8000);
  DAT_10017de0 = 0;
  DeviceIoControl(DAT_10017ca8,0x24804,&DAT_10017de0,1,(LPVOID)0x0,0,(LPDWORD)&DAT_10017cd4,
                  (LPOVERLAPPED)0x0);
  CloseHandle(DAT_10017ca8);
  return 1;
}

