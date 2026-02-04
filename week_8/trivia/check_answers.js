function check_planet(event)
{
    event.preventDefault(); // Prevent the form from submitting

    var trigger = event.srcElement;
    if(trigger.value != "Jupiter")
    {
        trigger.classList.add("WRONG_BTN");
        document.querySelector('#feedback1').innerHTML = 'Incorrect!';
    }
    else
    {
        trigger.classList.add("RIGHT_BTN");
        document.querySelector('#feedback1').innerHTML = 'Correct!';
    }

    setTimeout(() => {
         window.location.reload();
         }, 3000);
}

function check_bigger(event)
{
    event.preventDefault(); // Prevent the form from submitting

    var trigger = event.srcElement;
    var user_input = document.querySelector('#user_input');

    if(user_input.value != "Jupiter")
    {
        user_input.classList.add("WRONG_BTN");
        document.querySelector('#feedback2').innerHTML = 'Incorrect!';
    }
    else
    {
        user_input.classList.add("RIGHT_BTN");
        document.querySelector('#feedback2').innerHTML = 'Correct!';
    }

    setTimeout(() => {
         window.location.reload();
        }, 3000);
}
