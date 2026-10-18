const str = "Ultimate JavaScript / FrontEnd Guide";
const words = ['Front', 'End', 'JavaScript'];
// "Ultimate <strong>JavaScript</strong> / <strong>FrontEnd</strong> Guide"

function highlight(str, words) {
    const uniqWords = new Set(words); 
    const wordsArr = str.split(' '); 

    const result = wordsArr.map(w => {
        let output = ''
        
        if (uniqWords.has(w)) {
            output += `<strong>${w}</strong>`; 
        } else {
            for (let i = 0; i < w.length; i++) {
                const pre = w.slice(0, i + 1); 
                const suff = w.slice(i + 1); 

                if (uniqWords.has(pre) && uniqWords.has(suff)) {
                    output += `<strong>${pre}${suff}</strong>`; 
                } else if (uniqWords.has(pre) && !uniqWords.has(suff)) {
                    output += `<strong>${pre}</strong>`; 
                } else if (!uniqWords.has(pre) && uniqWords.has(suff)) {
                    output += `<strong>${suff}</strong>`; 
                }
            }
        }
        return output !== '' ? output : w; 
    })
    return result.join(' ')
}

const ans = highlight(str, words);

console.log('result!', ans)