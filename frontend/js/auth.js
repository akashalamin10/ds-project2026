function signUp(email, password) {
    return auth.createUserWithEmailAndPassword(email, password);
}

function signIn(email, password) {
    return auth.signInWithEmailAndPassword(email, password);
}

function signOutUser() {
    return auth.signOut();
}

function watchAuthState(onLoggedIn, onLoggedOut) {
    auth.onAuthStateChanged(function (user) {
        if (user) onLoggedIn(user);
        else onLoggedOut();
    });
}
