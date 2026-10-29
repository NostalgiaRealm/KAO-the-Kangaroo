/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000109b thunk_FUN_10001470
 * Signature and identifiers may be inferred. Body: 1000109b-1000109f
 * Decompiler message: 
 */

void thunk_FUN_10001470(void)

{
  if (DAT_100bed34 != (int *)0x0) {
    (**(code **)(*DAT_100bed34 + 0x50))(DAT_100bed34,*(undefined4 *)(DAT_100de130 + 4),8);
  }
  if (DAT_100bed38 != (int *)0x0) {
    (**(code **)(*DAT_100bed38 + 8))(DAT_100bed38);
    DAT_100bed38 = (int *)0x0;
  }
  if (DAT_100bed30 != (int *)0x0) {
    (**(code **)(*DAT_100bed30 + 8))(DAT_100bed30);
    DAT_100bed30 = (int *)0x0;
  }
  DAT_100bed54 = 0;
  return;
}

