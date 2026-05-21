let currentResourceName: string = "moha"

window.addEventListener('DOMContentLoaded', function () {
    this.window.addEventListener("message", function (e) {
        switch (e.data.type) {
            case ('getOCRResult'):
                Tesseract.recognize(
                    e.data.screenshoturl,
                    'eng',
                ).then(({
                    data: {
                        text
                    }
                }) => {
                    $.post(`https://${currentResourceName}/returnOCRResult`, JSON.stringify({
                        text
                    }));
                });
                break;
            case ('getResourcename'):
                currentResourceName = e.data.resourceName
        }
    })
})