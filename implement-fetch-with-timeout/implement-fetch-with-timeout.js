const button = document.getElementById('button');

button.addEventListener('click', () => {
  fetchWithTimeout('https://jsonplaceholder.typicode.com/todos/1', 1000)
    .then(resp => {
      console.log(resp);
    })
    .catch(error => {
      console.error(error);
    });
});

function fetchWithTimeout(url, timeout) {
  return new Promise((resolve, reject) => {
    const controller = new AbortController();
    const { signal } = controller;
    let timerId = null;

    fetch(url, { signal })
      .then(res => res.json())
      .then(res => {
        if (timerId) {
          clearTimeout(timerId);
        }
        resolve(res);
      })
      .catch(reject);

    timerId = setTimeout(() => {
      console.log('Aborted!');
      controller.abort();
    }, timeout);
  });
}