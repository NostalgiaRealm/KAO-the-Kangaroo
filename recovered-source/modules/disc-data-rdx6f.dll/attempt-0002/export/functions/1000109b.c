/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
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

