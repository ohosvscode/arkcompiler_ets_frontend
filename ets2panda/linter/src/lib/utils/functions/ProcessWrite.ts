export async function processSyncOut(message: string): Promise<void> {
  await new Promise((resolve) => {
    process.stdout.write(message, () => {
      resolve('success');
    });
  });
}

export async function processSyncErr(message: string): Promise<void> {
  await new Promise((resolve) => {
    process.stderr.write(message, () => {
      resolve('success');
    });
  });
}
